// Settings built into this unit. The parts marked SAME must match the receiver's config.h.
// What differs from unit to unit (its number, its key) is made or set on the unit and kept there.
#pragma once
#include <stdint.h>

#include "sensor_link.h"

// Not used by this kind of unit: it makes a key of its own at its first start (type "key" over USB).
constexpr uint8_t LINK_KEY[16] = {0x31, 0x9C, 0x47, 0xE0, 0x5B, 0x12, 0xAA, 0x6D,
                                  0x84, 0x3F, 0xC1, 0x70, 0x2E, 0xD9, 0x56, 0x0B};
// SAME: radio settings for the home receiver, inside India's licence-exempt 865-868 MHz band.
constexpr uint32_t LORA_HZ = 865402500;
constexpr uint32_t LORA_BANDWIDTH_HZ = 125000;
constexpr uint8_t LORA_SPREADING = 9;
constexpr uint8_t LORA_CODING = 7;
constexpr uint8_t LORA_SYNC = 0x12;
constexpr uint16_t LORA_PREAMBLE = 12;

constexpr uint32_t ANSWER_WAIT_MS = 1200;  // how long to listen for the receiver's answer

constexpr int8_t POWER_START_DBM = 14;
constexpr int8_t POWER_MIN_DBM = 2;
constexpr int8_t POWER_MAX_DBM = 20;

// LoRaWAN region: IN865, EU868, US915, AU915, AS923, AS923_2, AS923_3, AS923_4, KR920 or CN470.
// US915 and AU915 usually need sub-band 2, CN470 sub-band 1, the others 0.
#define LORAWAN_REGION IN865
constexpr uint8_t LORAWAN_SUB_BAND = 0;
constexpr uint8_t LORAWAN_PORT = 1;
// The Things Network allows 30 s of sending a day, which is 1250 ms an hour.
constexpr uint32_t LORAWAN_AIRTIME_MS_PER_HOUR = 1250;

// What this product is, and its settings with their first values. They can be changed on the
// receiver's web page, from the LoRaWAN gateway and over USB. Codes are in sensor_link.h.
constexpr sensorlink::ProductCode PRODUCT = sensorlink::kPumpStarterProduct;
constexpr const char* PRODUCT_NAME = "Pump starter";
static const sensorlink::Item PRODUCT_SETTINGS[] = {
    {sensorlink::kPeriodS, 60},
    // Least rest between a stop and the next start. In this time the water in the pipe stops turning
    // the pump backwards, and a PTC in the capacitor box cools down.
    {sensorlink::kRestS, 300},
    {sensorlink::kMostStarts, 20},   // in 24 hours. The pump's maker says how many are allowed
    {sensorlink::kLinkLossMin, 15},  // stops after this long without the receiver, 0 = keeps running
    {sensorlink::kProofS, 5},        // the contactor has to follow within this time
    {sensorlink::kMaxRunMin, 60},    // the longest run
    {sensorlink::kNormalMa, 0},      // current of the pump while it has water, 0 = no check for running dry
    // Dry when below this share of it. A single-phase motor's current falls less than its load does,
    // so this is higher than for three-phase motors. The README says how to find the right value.
    {sensorlink::kDryPercent, 75},
};

// The current clamp: amperes in the wire for 1 V at its output. An SCT-013-030 gives 1 V at 30 A.
constexpr float CLAMP_AMPS_PER_VOLT = 30.0f;

// After the red button, a trip of the overload relay, or a start or stop that was not obeyed, the page
// can't start the motor before somebody has turned the selector at the motor away from Remote and back. Keep this on.
constexpr bool RESET_AT_MOTOR = true;

// It listens between its reports, so it looks for an order this often.
#define SLEEP_STEP_MS 10

// Battery limits for a 3.7 V lithium cell
constexpr uint16_t BATTERY_SAVE_MV = 3550;    // below this, report hourly
constexpr uint16_t BATTERY_STOP_MV = 3300;    // below this, stop measuring and wait for sun
constexpr uint16_t BATTERY_SAVE_PERIOD_S = 3600;
