// Starts and stops a single-phase pump through a contactor, by order of the home receiver.
// Board: Seeed XIAO nRF52840 with a Wio-SX1262 radio, on the motor control unit's circuit board.
//
// Two bought relays in the pump panel do the switching:
//   PERMIT  (K1) on Remote the pump runs only while it holds, and it holds only while this program runs
//           and allows it.
//   START   (K2) closes for a moment. It never carries the start capacitor: the capacitor box switches
//           that off by itself.
// Wire them as in docs/wiring_diagram.pdf. K2 has a path of its own, and is NOT across the green button.
//
// The rules are in motor_logic.h, the connections in panel.h. Radio, settings and set-up over USB
// are the same in all products: sensor_node.h and order_node.h.
#include "order_node.h"

#include "motor_logic.h"
#include "panel.h"

// Used by both the motor task and the radio code, always inside a critical section
motor::Control control;
motor::Inputs inputs;
panel::Contacts contacts;
bool contactsLost = true;   // no good answer from the port expander
bool clampKnown = false, clampWrong = false;
uint32_t milliamps = 0;
uint64_t motorNow = 0;      // milliseconds since the start, never wraps
volatile uint32_t beats = 0;  // counts up while the motor task runs

struct Lock {
  Lock() { taskENTER_CRITICAL(); }
  ~Lock() { taskEXIT_CRITICAL(); }
};

// The converter's 5 V, or a USB cable
bool mainsOn() { return NRF_POWER->USBREGSTATUS & POWER_USBREGSTATUS_VBUSDETECT_Msk; }

// The voltage relay and the dry-running relay cut the contactor's coil and open the SUPPLY input at
// the same moment. So that this isn't taken for the red button, an opened contactor is believed only
// after this many readings, 10 ms apart, and SUPPLY is always seen first.
constexpr int OPEN_READINGS = 15;

// The radio part of the program tells that it still runs. Without it no order to stop would be heard.
volatile uint32_t loopAt = 0;
constexpr int32_t MOST_SILENT_S = 60;
void radioPartRuns() { loopAt = xTaskGetTickCount(); }

// sensor_node.h asks: a weak battery must not make the unit report seldom or stop listening while the 24 V is there
bool supplied() { return mainsOn(); }

// ---------- The motor task ----------

void motorTask(void*) {
  static panel::Expander expander;
  static panel::Clamp clamp;
  panel::Contacts seen, before;
  uint32_t lastTick = xTaskGetTickCount(), goodAt = lastTick;
  uint64_t ticks = 0;
  bool level = false, lost = true;
  int open = 0;
  for (uint32_t turn = 0;; turn++) {
    vTaskDelay(1);  // one tick is just under a millisecond
    const uint32_t tick = xTaskGetTickCount();
    ticks += static_cast<uint32_t>(tick - lastTick);
    lastTick = tick;
    const uint64_t now = ticks * 1000 / configTICK_RATE_HZ;

    // The permit relay holds only while this pin keeps changing. If the program hangs, it lets go.
    level = control.permit() && !level;
    digitalWrite(panel::PIN_PERMIT, level ? HIGH : LOW);
    clamp.sample();

    if (turn % 10) continue;
    panel::Contacts fresh;
    if (expander.exchange(control.startPulse(now), control.permit(), fresh) && fresh.known) {
      goodAt = tick;
      // A contact bounces, so two readings in a row have to agree
      if (fresh.remote == before.remote) seen.remote = fresh.remote;
      open = fresh.runs ? 0 : open + 1;
      if (fresh.runs && before.runs) seen.runs = true;
      if (open >= OPEN_READINGS) seen.runs = false;
      if (fresh.healthy == before.healthy) seen.healthy = fresh.healthy;
      if (fresh.supply == before.supply) seen.supply = fresh.supply;
      before = fresh;
      lost = false;
    } else if (tick - goodAt > configTICK_RATE_HZ / 4) {
      // Without its inputs the unit knows nothing, so nothing is allowed
      seen = before = panel::Contacts();
      lost = true;
    }

    Lock lock;
    motorNow = now;
    contacts = seen;
    contactsLost = lost;
    inputs.remote = seen.remote;
    inputs.contact = seen.runs;
    inputs.tripped = !seen.healthy;
    inputs.supplyOk = seen.supply;
    inputs.power = !lost && mainsOn();
    clampKnown = clamp.plausible();
    clampWrong = clamp.ready() && !clamp.plausible();
    milliamps = clamp.milliamps();
    inputs.currentKnown = clampKnown;
    inputs.currentMa = milliamps;
    // The other task may have told after `tick` was read, so the difference can be below 0
    if (static_cast<int32_t>(tick - loopAt) > static_cast<int32_t>(MOST_SILENT_S * configTICK_RATE_HZ)) control.deaf(now);
    control.step(inputs, now);
    beats++;
  }
}

// ---------- What the shared code asks for ----------

void takeMotorSettings() {
  motor::Settings s;
  s.restS = setting(sensorlink::kRestS);
  s.mostStarts = setting(sensorlink::kMostStarts);
  s.linkLossMin = setting(sensorlink::kLinkLossMin);
  s.proofS = setting(sensorlink::kProofS);
  s.longestRunMin = setting(sensorlink::kMaxRunMin);
  s.normalMa = setting(sensorlink::kNormalMa);
  s.dryPercent = setting(sensorlink::kDryPercent);
  s.flowMa = uint32_t(CLAMP_AMPS_PER_VOLT * 1000 / 30);
  s.resetThere = RESET_AT_MOTOR;
  Lock lock;
  control.settings = s;
}

sensorlink::Why whyFor(motor::Reason r) {
  switch (r) {
    case motor::Reason::kNone: return sensorlink::kNoReason;
    case motor::Reason::kNotRemote: return sensorlink::kNotOnRemote;
    case motor::Reason::kTripped: return sensorlink::kIsTripped;
    case motor::Reason::kSupply: return sensorlink::kNoSupply;
    case motor::Reason::kResting: return sensorlink::kResting;
    case motor::Reason::kTooManyStarts: return sensorlink::kTooManyStarts;
    case motor::Reason::kStillRunning: return sensorlink::kStillStopping;
    case motor::Reason::kResetThere: return sensorlink::kStoppedHere;
    default: return sensorlink::kUnitFault;
  }
}

uint8_t lastWhy = sensorlink::kNoReason;

void obeyOrder(const sensorlink::UnitOrder& order, sensorlink::UnitReply& reply) {
  const bool start = order.action == sensorlink::kStart;
  Lock lock;
  if (start && contactsLost) {
    reply.why = lastWhy = sensorlink::kUnitFault;
    return;  // kOrderRefused is filled in already
  }
  if (start && control.permit()) {
    reply.why = sensorlink::kAlreadyRunning;
    return;
  }
  if (!control.order(start, inputs, motorNow)) {
    reply.why = lastWhy = whyFor(control.refused());
    reply.waitS = control.restLeftS(motorNow);
    return;
  }
  if (start) lastWhy = sensorlink::kNoReason;
  reply.result = sensorlink::kOrderTaken;
  reply.why = sensorlink::kNoReason;
}

uint8_t unitState() {
  Lock lock;
  return (control.running() ? sensorlink::kStateRunning : 0) | (inputs.remote ? sensorlink::kStateRemote : 0) |
         (!contactsLost && inputs.remote && inputs.tripped ? sensorlink::kStateTripped : 0);
}

// What the receiver should hear about at once
uint32_t picture() {
  Lock lock;
  return control.running() | inputs.remote << 1 | inputs.tripped << 2 | inputs.supplyOk << 3 |
         control.notObeyed() << 4 | control.dry() << 5 | contactsLost << 6 |
         control.waitsForReset() << 7;
}
uint32_t told = 0;
bool toldMains = false;

// The motor task has to count up. If it stands still, the permit has dropped already: start again.
void lookAfterMotorTask() {
  static uint32_t lastBeats = 0, changedAt = millis();
  if (beats != lastBeats) {
    lastBeats = beats;
    changedAt = millis();
  } else if (millis() - changedAt > 3000) {
    NVIC_SystemReset();
  }
}

void measure(sensorlink::Report& report, float) {
  radioPartRuns();
  takeMotorSettings();
  told = picture();
  toldMains = mainsOn();
  Lock lock;
  auto& v = report.values;
  const bool known = !contactsLost;
  if (known) {
    // Without its 24 V the unit sees every contact as open, and with the contacts' own 24 V wire off too. On
    // Local the pump may run all the same, so then nothing is said about it. V may be a bridge at the
    // unit's own terminals, so a closed V proves nothing.
    const bool sees = contacts.remote || contacts.runs || contacts.healthy;
    if ((toldMains && sees) || control.running()) v.add(sensorlink::kRunning, control.running());
    if (toldMains) v.add(sensorlink::kRemoteAllowed, inputs.remote);
    // Without its 24 V the contacts say nothing about the motor's protection
    v.add(sensorlink::kTripped, toldMains && inputs.tripped);
    // Its relay is fed from behind the overload relay, so a trip opens this input too
    v.add(sensorlink::kSupplyFault, toldMains && !inputs.supplyOk && !inputs.tripped);
  }
  v.add(sensorlink::kNotObeyed, control.notObeyed());
  v.add(sensorlink::kRunningDry, control.dry());
  const bool clampWanted = control.settings.normalMa > 0;
  v.add(sensorlink::kSensorFault, !known || (clampWanted && clampWrong));
  v.add(sensorlink::kMainsOn, toldMains);
  if (clampKnown) v.add(sensorlink::kCurrent, milliamps);
  v.add(sensorlink::kRunTime, control.runMinutes(motorNow));
  v.add(sensorlink::kStarts24h, control.starts24h(motorNow));
  v.add(sensorlink::kRefusedWhy, control.waitsForReset() ? uint8_t(sensorlink::kStoppedHere) : lastWhy);
}

bool reportNow() {
  radioPartRuns();
  lookAfterMotorTask();
  return picture() != told || mainsOn() != toldMains;
}

void reported(bool delivered) {
  // New settings came with the answer
  takeMotorSettings();
  if (!delivered) return;
  Lock lock;
  control.heard(motorNow);
}

void prepareSensor() {
  // First of all: no permit
  pinMode(panel::PIN_PERMIT, OUTPUT);
  digitalWrite(panel::PIN_PERMIT, LOW);
  pinMode(panel::PIN_EXPANDER, OUTPUT);
  digitalWrite(panel::PIN_EXPANDER, HIGH);
}

void setup() {
  beginNode();
  takeMotorSettings();
  control.begin(0);
  radioPartRuns();
  xTaskCreate(motorTask, "motor", 512, nullptr, TASK_PRIO_HIGH, nullptr);
}

void loop() { runNode(); }
