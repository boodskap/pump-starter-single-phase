# Single-phase Pump Starter

Starts and stops a 230 V single-phase water pump from a web page, by LoRa radio: a borewell submersible, an openwell pump or a surface pump of up to about 3 HP. This repository has our 24 V control unit, which you can print and build, and the plan of a small pump panel around it, made of bought and rated parts. A qualified electrician builds and fits the panel. Mains voltage never enters our unit.

![Cutaway of the control unit on a wall above the pump panel, with its battery, control board and cables](docs/images/cutaway.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.**

> [!CAUTION]
> - **Never for a pump in water that people can be in:** a pool, a fountain, a pond, or a tank or well while somebody cleans or repairs it. A fault in the pump can make that water deadly.
> - **A pump that starts by itself can kill.** Couplings and belts guarded, and a sign "This pump can start at any time without warning" at the pump, the panel and the well.
> - **Before anybody touches the pump, its pipe or its cable, or goes into the well or tank: isolator off, locked, and proved dead.** The selector on Off is not enough.
> - **Capacitors stay charged after the power is off.** The electrician discharges them before touching anything.
> - **A stop by radio is not an emergency stop.** Radio can fail. The red button and the isolator have to work without this unit, and do in the wiring below.
> - Not for fire pumps, for fuel or other liquids that burn, or for explosive areas.

## Who it is for

Homes, farms and housing societies where somebody walks to the pump only to press a button. Choose this one if your pump runs on **230 V between a live wire and neutral**. If your panel has a push-button starter with a contactor already, the [Motor Starter Add-on](https://github.com/boodskap/motor-starter-addon) may be all you need. Three-phase pumps need the three-phase starter.

## What it does

- **Starts and stops from the [LoRa Receiver's](https://github.com/boodskap/lora-receiver) web page** on your Wi-Fi, or with a [wireless button](https://github.com/boodskap/motor-button).
- **From anywhere through [Boodskap](https://boodskap.io)**, an IoT platform, if you [switch that on](https://github.com/boodskap/lora-receiver#from-boodskap-from-anywhere) for this pump on the receiver's page. It is off at first. Orders over LoRaWAN are not possible yet.
- **By itself, if you set a [rule](https://github.com/boodskap/lora-receiver#by-a-sensor-such-as-a-pump-by-the-level-in-a-tank)** on the receiver's page, such as "start when the [tank](https://github.com/boodskap/tank-sensor) is low, stop when it is nearly full". "The page" below always means Boodskap, the button and a rule too.
- **Tells the truth about the pump.** "Running" comes from the contactor's own contact and from the measured current, never from the order.
- **Looks for dry running** in three ways: by the current, by a longest run, and with a bought dry-running relay that works without our unit.
- **Rests the pump for 5 minutes** between runs, for the reasons [below](#the-start-capacitor).
- **Fails towards off.** On Remote, the pump can run only while a "permit" relay is held. If the program hangs, the supply goes or a wire to that relay breaks, it lets go.
- **Stays off after a power cut** or a restart, until it gets a new start order. **With a rule, that can come by itself** after the 5 minutes of rest.
- **Respects the red button.** After somebody pressed it, or the overload relay tripped, the page can't start the pump until somebody has turned the selector at the panel away from Remote and back. The same goes when the pump didn't start or stop as told. A press while the pump is off and no start is ordered can't be seen.
- **Has a Local / Off / Remote selector.** On Local the two buttons work without the unit, and the overload, voltage and dry-running relays still protect the pump.
- **Refuses strangers.** Each unit makes its own secret key. A recorded or delayed start order does nothing.

```mermaid
flowchart LR
  W[Receiver's web page] -- start, stop --> R[LoRa receiver]
  R -- LoRa --> U[Motor control unit, 24 V]
  U -- permit and start relays --> P[Pump panel: contactor, overload]
  P --> C[Capacitor box]
  C --> M[Pump]
  P -- contactor, trip, voltage, water, current --> U
```

## How it fits together

![Exploded view of the unit with every printed part and board named](docs/images/exploded.png)

The pictures are drawn from the 3D model. The panel stands for what your electrician builds, and the capacitor box is not drawn. The board is simplified, and the magnetic contacts, screws and most wires are not drawn. The case is 84 × 121 × 24 mm. Its words stand upright when it hangs with its cables downward.

## Parts and cost

About **₹5,000** for the unit and **₹15,000 to ₹20,000** for the panel, without the pump's cable, before delivery and work. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your units and sensors.

**The unit**

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| Recom R-78HB5.0-0.5L converter, 9 to 72 V in, 5 V out (DigiKey India) | 1,423 |
| MCP23S17-E/SO port expander ([ElectronicsComp](https://www.electronicscomp.com/mcp23s17-e-so-microchip-i-o-expander-16-bit-serial-spi-18-v-55-v-soic-28-pins), ₹177 + GST) | 209 |
| All other small parts of the [parts list](hardware/pcb/fabrication/motor_control_unit_parts_list.csv), with the two screw terminals | 450 (est.) |
| Circuit board, four layers, your share of a small order | 350 (est.) |
| SCT-013-030 current clamp, 30 A / 1 V ([ElectronicsComp](https://electronicscomp.com/sct-013-030-30a-non-invasive-ac-current-sensor-clamp-sensor), ₹375 + GST) | 443 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, **at most 50.5 mm long with that board**: measure it, and never press a longer one in ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which nobody has made or tested yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Screws: 4 pan head M2 × 5 (board), 4 pan head M2.5 × 10 (cable bars), 3 pan head M2.5 × 8 (pack's cover), 4 countersunk M2.5 × 8 (lid), 4 pan head wall screws 4 mm thick, with plugs | 50 (est.) |
| About 100 g of PETG or ASA filament | 110 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

**In the pump panel, bought and fitted by the electrician**

**The motor's plate decides the sizes.** Write down its current, voltage and capacitor values first. The largest pump this plan is meant for has 20 A on its plate, which is roughly 3 HP.

| Part | What to ask for | About ₹ |
|---|---|---|
| Panel box | closed, earthed if it is metal, IP54 or better, roomy enough that mains and 24 V wires stay apart | 1,500 (est.) |
| **Q0, breaker** | two poles, **against short circuits: never leave it out**, F1 can't do that. Sized by the electrician for the wires, for the pump's start (often D curve) and within what the makers of KM and F1 allow in front of them | 700 (est.) |
| Q1, isolator | two poles, at least Q0's amperes, takes a padlock when off. If Q0 is approved as an isolator and takes a lock, it can be Q1 too | 600 (est.) |
| Earth-leakage protection | 30 mA, **type A**, without delay, two poles, at least Q0's amperes, in front of the panel. A breaker with it built in (RCBO) does both jobs. A long wet cable can leak enough to trip it. Then the electrician looks for the leak and doesn't take the protection out | 1,500 (est.) |
| Wires and pump cable | thick enough for Q0's amperes, the heat in the panel and the length. Too thin a cable to a deep well costs voltage, and the pump may not start | by length |
| Surge protector | advised where power comes on overhead lines, chosen for your earthing system | 1,000 (est.) |
| KM, contactor | three poles, 230 V AC coil, AC-3 rating of at least 1.5 times the current on the plate, with one normally open contact for holding. For 20 A that is a 32 A one | 900 to 2,500 (est.) |
| Extra auxiliary contact on KM | normally open, rated for 24 V DC at 5 mA, with protective separation from the mains contacts beside it | 200 (est.) |
| Suppressor across KM's coil | the one that the contactor's maker sells for it | 150 (est.) |
| F1, overload relay | fits KM, three poles, its scale includes the current on the plate, trip class 10 or 10A unless the pump's maker names another, **set to manual reset** | 900 (est.) |
| **Capacitor box** | see [below](#the-start-capacitor). None, if the motor has its capacitor built in | 1,000 to 2,500 (est.) |
| Green and red button | 22 mm: one normally open and one normally closed contact | 200 (est.) |
| S1, selector | 22 mm, three positions that stay, left - 0 - right, with **four** normally open contact blocks: one that closes at the left, three at the right. One of the three carries 24 V, so its circuit needs protective separation from the others. Label it LOCAL, OFF, REMOTE. On many brands a block works only on the side it is clipped to, and three may not fit on one side: a cam switch 1-0-2 made with these four contacts is the other way | 700 to 1,500 (est.) |
| K1, permit relay | 24 V DC coil of at most 40 mA, **two** changeover poles, 250 V contacts with an AC-15 rating above the pull-in current of KM's coil, **reinforced insulation (protective separation) between coil and contacts**, with socket | 500 (est.) |
| K2, start relay | the same, one pole is enough | 500 (est.) |
| K3 "no trip" and K4 "voltage and water good" | two relays with a **230 V AC coil**, reinforced insulation between coil and contacts, one changeover pole that also switches 24 V DC at 5 mA well (gold-plated or bifurcated contacts) | 1,000 (est.) |
| KV, voltage relay | single-phase, under- and over-voltage, contact closed while the voltage is good, with an adjustable delay. Its lower limit is set above the voltage at which KM, K3 and K4 surely pull in (often 85% of 230 V, so about 200 V) and within what the pump's maker allows. Below that KM can chatter and burn, and the pump runs hot | 1,000 (est.) |
| LL, dry-running relay | see [Dry running](#dry-running). Contact closed while there is water, **also while the pump is off** | 1,500 (est.) |
| 24 V DC supply | certified, isolated output (SELV), DIN rail, **0.3 to 1 A**, such as Mean Well HDR-15-24 ([DigiKey India](https://www.digikey.in/en/products/filter/industrial-din-rail-power-supplies/1064), ₹1,110 before tax). Fed **between the isolator and the contactor, never from before the isolator**, so that the isolator makes the whole panel dead. Its minus is not joined to earth | 1,310 |
| F2 for the control circuit, and a breaker for the 24 V supply and the relays | 2 A for F2, and never more than the data sheets of K1, K2, KV, LL, S1, F1, KM's holding contact, the emergency stop and the buttons allow for their contacts: behind a bigger one, a contact can stay welded after a short. The other one as the supply's maker says | 300 (est.) |
| Eight-core cable, 6 to 6.5 mm thick outside, 0.2 mm² or more per core, and a two-core cable of the same thickness | at most 10 m | 400 (est.) |

KV and LL are strongly advised. Where the voltage is often low, KV is a must, and where the well can run dry, LL is. If one is missing, its two wires are joined. If both are missing, K4 goes too, and terminal V gets a bridge to 24, both ends in the unit's own terminal. **Both need a plain relay contact as their output, with no suppressor across it.** An electronic output leaks enough to hold K4 in, and then the unit doesn't see that the water is gone.

### The start capacitor

A single-phase motor can't start without help. Many pumps use a **start capacitor**, which must be switched off again within a second or so. If it stays in, it overheats and can burst, and the motor's start winding burns.

| Your pump | What to use |
|---|---|
| Capacitor and switch are built into the motor (many surface pumps) | No box. The panel feeds the motor straight |
| Only a run capacitor, which stays in all the time | The box with the run capacitor that the maker names |
| Start and run capacitor (most borewell pumps with three wires) | A control box that switches the start capacitor off **by itself**, with a start relay (voltage or current type) or a PTC. The best choice is the pump maker's own box |

> [!CAUTION]
> **Many cheap panels put the start capacitor in for as long as you hold the green button.** Such a button has no automatic switch, and nobody holds it when the page starts the pump. Never wire K2, or our unit, in its place. Buy a box with an automatic start switch. "Automatic" panels that start the pump by themselves when the power returns can't be used either.

The capacitors need the capacity and the voltage on the motor's plate or in its papers, never "about the same", and a resistor that discharges them.

**Why it rests for 5 minutes.** A PTC has to cool before it works again. Two makers of such parts, [Tecumseh](https://www.tecumseh.com/userfiles/documents/engineering-policies/ptc-start-assist-devices_en.pdf) and [Vishay](https://www.vishay.com/docs/23086/ptc305c.pdf), speak of 3 minutes, or 3 to 5. And when the check valve leaks, the water in the pipe falls back and turns the pump backwards for a while. A pump that is started then can break its shaft. A shorter `rest_s` needs the pump maker's word.

## Printing

> [!TIP]
> Measure the spring contacts, the charger board, the battery cell and your cables before you print. If yours differ, change `contact_l`, `contact_w` and `cable_d` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). A cable that is too thin for the bar needs a layer of heat-shrink tube.

Use PETG or ASA and 0.2 mm layers. Do not use PLA, because the charger gets warm and the latch bends often. The files already lie the right way up. Nothing needs supports.

| File in [`hardware/stl`](hardware/stl) | Copies | Walls | Infill |
|---|---|---|---|
| `case.stl` | 1 | **6** | **50%** |
| `lid.stl` | 1 | 4 | 30% |
| `pack_shell.stl` | 1 | 4 | 30% |
| `pack_cover.stl` | 1 | 4 | 60% |
| `cable_bar.stl` | 2 | 4 | 100% |

[`motor_control_unit_plate.3mf`](hardware/motor_control_unit_plate.3mf) holds the parts together, and [`motor_control_unit.step`](hardware/motor_control_unit.step) is for changing them in a CAD program.

**In a computer simulation** at 40 °C, a case printed like this and held by all four wall screws carried these brief loads:

| Load | How many times over |
|---|---|
| 60 N (6 kg) pull on the panel cable | 3.4 |
| 60 N pull on the supply cable | 4.9 |
| 50 N tug at either cable, away from the wall | 2.1 |
| 20 N pull on the lid | 11 |

These are estimates and not physical tests. The tug away from the wall is the weak one, so clip the cables to the wall close to the case. Print the battery pack first and try its latch, because its release was calculated and not tried.

## Wiring

![Wiring diagram: the 24 V side, the 230 V control circuit and the pump circuit](docs/images/wiring.png)

There is also a [PDF to print](docs/wiring_diagram.pdf). Contact numbers are the usual ones. Follow those on your parts.

**Terminal PANEL, 24 V only**

| Terminal | Goes to | Closed or on means |
|---|---|---|
| 24 | **plus:** the A1 side of both coils, and one side of the contacts below. Both 24 terminals are the same. **Take it only from here.** The contacts numbered 24 on S1 and K1 carry mains | |
| P | coil of K1, A2 side | the pump may run on Remote |
| S | coil of K2, A2 side. A relay or socket with a diode or light works only this way round | start, for under a second |
| R | S1, a contact that closes on Remote | orders are allowed |
| M | contactor KM, free normally open contact | the contactor is in |
| T | K3, normally open contact | overload relay healthy, control voltage there |
| V | K4, normally open contact | voltage and water are good |
| A, B | the two wires of the current clamp, either way round, in a lead **of its own** | |

**Pump circuit.** The live wire goes through **two** poles of KM and F1, one after the other, and neutral through the third. An overload relay with an unused pole can take that for a lost phase and trip. It also gives KM two gaps in the live wire.

1. Q0 → Q1 → KM 1-2 → F1 1-2 → back to KM 3 → KM 3-4 → F1 3-4 → capacitor box, live.
2. Capacitor box, neutral → F1 6-5 → KM 6-5 → Q1.
3. The clamp goes round the one wire between F1 and the capacitor box. Never round a whole cable: that reads nothing.
4. The pump's earth is a wire of its own, besides the two or three that drive the motor. It goes to the panel's earth bar, and from there to the supply's earth. The panel box, **the capacitor box**, a metal door and the pipe, if they are metal, are joined to the same bar. No switch and no fuse in any of it.

**Control circuit,** all of it in the live wire, never in neutral:

1. F2, then F1's normally closed contact 95-96. K3's coil goes behind it.
2. KV's contact, then LL's contact. K4's coil goes behind them.
3. The emergency stop, if there is one, and the red button.
4. Then the path splits. **S1 Local** leads to the green button. **S1 Remote** (23-24) leads through pole 1 of K1 to the same point. KM's holding contact stays across the green button.
5. K2 has a path of its own: **a second Remote contact of S1 (33-34), then pole 2 of K1, then K2,** to KM's coil. Don't save that second contact by joining it to the first one: on Local, current would then run backwards through pole 1.

### Why it is wired like this

- F1, KV, LL, the emergency stop and the red button cut KM's coil themselves. They work on Local and on Remote, and when our unit is dead.
- Every contact that the unit reads is closed when things are good, so a broken wire looks like a fault and stops the pump.
- KV and LL let the page start the pump again when voltage or water is back. The red button and a trip don't: somebody has to go there. K4 is how the unit tells the two apart.
- The permit relay is held by two transistors in series. Each needs its input to change 500 times a second, which only a working program does. The relay should let go within about a second of a hang, by calculation.
- A stuck K2 alone can't start the pump, because its path runs through K1 too.
- The clamp's lead stays out of the panel cable. A short from P to a clamp wire could hold K1.
- The battery feeds only the radio, so that a power cut is reported. It can't hold a relay.

## Dry running

Water cools and greases a borewell pump. Without it, it can be ruined within minutes. Use at least two of these:

1. **A bought dry-running relay (LL).** The surest of the three, because it needs neither our program nor the radio. Either a level relay with probes hanging in the borewell, or one that watches the motor's load. A level relay's probes must be on a safe, isolated low voltage. A relay that watches the load must keep its contact closed while the pump is off, or the pump can never start.
2. **The current, watched by our unit** (`normal_ma` and `dry_percent`). It stops the pump when the current stays low for 10 seconds, not counting the first 10. **With a single-phase motor this can miss a dry pump,** because much of its current flows whether it works hard or not.
3. **The longest run,** `max_run_min`. Set it a little longer than your tank needs.

**Finding the right `dry_percent`,** with a multistage centrifugal pump that has water:

1. Leave `normal_ma` on 0, or the unit may stop the pump in the middle of the test. The electrician reads the current with a clamp meter, because the page shows a new value only once a minute.
2. Read it after two minutes of normal pumping. Compare it with `current` on the page after the next report. They should agree within a tenth.
3. If the pump's maker allows it, close the delivery valve for **less than a minute**, read the clamp meter again, and open the valve. The pump now does less work. A dry pump does less still, so this is a careful guess, not a test of running dry. Only try it when pipe and fittings stand the pump's full pressure, and never with a pump that pushes a fixed amount, such as a screw pump: that bursts the pipe.
4. Now enter the first reading as `normal_ma` (7.5 A is 7500), and set `dry_percent` between the two. If 8 A fell to 5.6 A, that is 70%, so 80 to 85 is right. A valve that is closed on purpose then stops the pump too.
5. **If the current falls by less than a fifth, it can't tell you anything.** Set `normal_ma` to 0 and fit LL.

Never run a pump dry to test this. Do it again after the pump or a capacitor was changed. The mains voltage moves the current too, so a stop or two without a reason is possible.

## What can still go wrong

| What happens | What the design does |
|---|---|
| The unit loses power, hangs or restarts | K1 lets go and the pump stops. It stays off |
| The unit's radio part stands still, while the rest works on | No order would get through any more, so K1 lets go within about a minute and the pump stops |
| The wire at P touches the supply's minus | It is like a stuck K1: **a stop by radio does nothing.** At S, it is like a stuck K2. That is why the supply's minus must not be joined to earth, or a chafed wire on the panel's metal does the same |
| The receiver or the radio fails | The pump stops after `link_loss_min`, 15 minutes at first |
| The well runs dry, or the voltage is bad | LL stops the pump, or KV does after its delay, and K4 tells the unit. The page reports `supply_fault`, and can start the pump when it is over. **A rule then starts it by itself.** The relays' own lights say which one it was |
| Dry, and no LL is fitted | Only the current and the longest run can stop it, and **the current may miss it** |
| Somebody presses the red button and the page says Start | Refused until the selector was turned away from Remote and back. A press while the pump is off can't be seen, unless it is still held when the page says Start: then nothing starts, and the page is locked out too |
| A short dip in the mains drops the contactor | The unit can take it for the red button or a trip, and then somebody has to go there. Where that happens often, a supply that holds the control circuit through dips is one for the electrician to plan |
| Somebody presses the red button and switches the isolator off within 2 seconds | It looks like a power cut. When the power is back, the pump stays off, but the page, or a rule by itself, can start it. **So lock the isolator, and turn the selector to Off before you go near the pump** |
| Power cut and return | Stays off until a new order. The unit reports the cut from its battery. A rule can start the pump again after the rest |
| Overload relay trips and resets itself | Stays off until the selector was turned away from Remote for a second, **with the overload relay already reset**. Set the overload relay to **manual** reset all the same |
| The 24 V wire to all the panel's contacts is loose | K1 lets go and stays off. What was locked stays locked, because the selector only counts while T and V are closed |
| **Only the wire at R is loose** | K1 lets go too. But the unit takes that for the selector, so after a second it releases a lock. **Have a panel that stops now and then for no reason looked at, with the isolator locked** |
| The start switch in the capacitor box sticks | The current stays high. **F1 may trip too late: the capacitor can burst, and the winding can burn.** Keep the box closed, and isolate a pump that hums or sounds different. The unit has no check of its own for this |
| KV's or LL's contact sticks | That protection is gone, on Local too, and nothing reports it. Test both once a year (below) |
| A short circuit in the pump, its cable or a capacitor | Only Q0 clears it. KM can weld from it, so the electrician checks KM before power comes back |
| A capacitor fails | The motor hums and doesn't turn, or runs hot. The unit sees current and says `running`. F1 has to trip |
| The clamp's wire breaks | The unit reports `sensor_fault` if `normal_ma` is set, and goes on **without its check for running dry** |
| K2 sticks | A stop from the page still works, and `not_obeyed` can't see the fault. **After a short press of the red button the pump can start again for up to a second,** until K1 lets go. **After a very short tap, under about 0.2 seconds, it can simply run on, and the unit notices nothing.** So **hold the button for 2 seconds, and turn the selector to Off**. Test K2 once a year (below) |
| **K1's contact sticks** | **A stop by radio does nothing, and the green button can start the pump on Remote.** The unit reports `not_obeyed`. The red button, the selector and the isolator still work. After that the page can't start the pump until the selector was turned. **Don't turn it back to Remote before an electrician has changed K1** |
| **The Local contact of the selector sticks** | **Neither the selector nor a stop by radio stops the pump, and the green button starts it in every position.** The red button, F1, KV, LL and the isolator still work. The unit reports `not_obeyed` when a stop fails. Test it once a year (below) |
| **The green button or the contactor's holding contact sticks** | **On Local the pump starts by itself:** when somebody turns the selector to Local, when the red button is let go, and when the power, the water or the voltage comes back. On Remote it starts only with an order, but there a short tap on the red button can let it run on. Test it once a year (below) |
| **A control wire behind the red button touches a live wire** | **The pump can start by itself, and in the worst place only the isolator stops it.** The red button, the emergency stop, the overload relay, KV, LL and the selector may do nothing any more. Lock the isolator until the wire is repaired. **Lead all wires behind the red button apart from those that are always live.** The tests of the red button, when fitting and later, show it |
| **The contactor itself sticks** | **Nothing but the isolator or breaker stops the pump.** The unit reports `not_obeyed`. It does that only after a stop from the page or by itself, with the selector left on Remote. If the pump runs on after the red button or on Off, no alarm comes. **Lock the isolator until the contactor has been changed: when it is switched on again, the pump runs at once.** |
| **One or two of its three poles stick** | The pump stops, because all three are in one line, and **nobody notices, but the pump's wires can still be live.** That is why the isolator comes first. Test it once a year (below) |
| The wire at M breaks while the pump runs | The unit stops it, and reports `not_obeyed` if the clamp still sees current |
| Somebody turns the selector to Remote while the page has no order | Nothing starts |

## Circuit board

The pictures of the board are [at the top of this page](#single-phase-pump-starter).

This product needs its circuit board. The permit circuit is too important for a perfboard version, so we don't give one.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/motor_control_unit_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

| In [`hardware/pcb`](hardware/pcb) | For |
|---|---|
| `motor_control_unit.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | Changing the board in KiCad 9 |
| [`motor_control_unit_gerbers.zip`](hardware/pcb/fabrication/motor_control_unit_gerbers.zip) | The board maker. Order **4 layers**, 1.6 mm, lead-free finish |
| [`motor_control_unit_parts_list.csv`](hardware/pcb/fabrication/motor_control_unit_parts_list.csv), [`motor_control_unit_placement.csv`](hardware/pcb/fabrication/motor_control_unit_placement.csv) | Having the small parts fitted. Choose the shop's part numbers yourself, and check each part's direction in the maker's preview |
| [`motor_control_unit_schematic.pdf`](hardware/pcb/fabrication/motor_control_unit_schematic.pdf), [`motor_control_unit_assembly_drawing.pdf`](hardware/pcb/fabrication/motor_control_unit_assembly_drawing.pdf) | Building and reviewing. The drawing has every part's name. Some did not fit on the board itself |

**Assembly:**

1. Have the board maker solder the small parts, or do it yourself with the assembly drawing. Then solder the converter, the capacitor (mind its plus), the terminals and the plugs.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with these wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them short.
3. Solder two rows of 7 pins for the radio board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Never plug it straight onto the XIAO here. Fit the antenna.
4. Check with a meter that BAT+ and GND, 3V3 and GND, 5V and GND, and SUPPLY + and − are not joined.
5. Give it power from USB first, without the lithium cell and with nothing on the terminals. Load the program. Take USB off.
6. Cut all soldered pins under the board to 2 mm or less. Lay the board on the case's four posts and hold it with four **M2 × 5 mm** screws. Longer ones can come through the floor.
7. Check the pack's polarity with a meter, and plug it in.

The computer found no part of the board in the way in the case. The heights of the radio board's socket (8.5 mm) and pins are our estimates, and leave little room under the lid, so measure a kit before you order boards.

The EXTENSION pins are for the later products of this family. Leave them free.

## Loading the firmware

> [!WARNING]
> Never connect the XIAO to a computer while wires are on the terminals SUPPLY or PANEL. For an update of a unit that is fitted, the electrician locks the isolator off, and undoes and insulates them. **Fit the antenna before you power the radio.**

1. In the Arduino IDE's Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/pump_starter`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.
4. Open the Serial Monitor with line ending "New Line" and type `key`. It shows the unit's number and its own secret key. Write both down and keep the key to yourself: **whoever has it can start the pump.**

You don't change `LINK_KEY` for this product. It isn't used.

## Putting it together

Finish all the soldering before the LiPo cell goes in, and **never cut or solder on the board while the pack is plugged in.**

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening, and crimp the BATTERY plug on.
2. Keep the four wall screw holes free: two are beside the board, and two are under the pack. Lay the antenna flat along a side wall.
3. Wire the pack: first OUT+ and OUT− to the flat half of the contacts, and the cell last, red to B+ and black to B−. Keep the cell's bare wires apart all the time, do not solder onto the cell itself, and if its plug has to go, change **one wire at a time**.
4. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.

## Testing it on the table

**Do this before any electrician comes.** You need the 24 V supply, two 24 V relays as K1 and K2, and four switches from 24 to R, M, T and V. Feed all four switches by **one** wire from 24, because one test takes it out. No mains.

**Two rules, or the tests prove nothing.** Press Start only when the rest is over, a minute after the last stop: before that, every unit refuses. And read the reason on the page: a locked unit says "It was stopped at the motor, or its protection tripped", and nothing else counts as a lock.

**Whenever K1 lets go, open M at once,** as a contactor would, unless the table says otherwise. "Drop K1" means within a second. If M opens later than 2 seconds after the stop, the unit asks for a turn of the selector (R open for 2 seconds) before the next start.

| Do this | It should |
|---|---|
| Close R, T and V, and open M. Press the XIAO's reset button, wait until the page hears the unit, and press Start within the first minute | refuse: the pump has to rest for 5 minutes after the unit starts. **Set `rest_s` to 60 for these tests, and back to 300 after them** |
| Press Start after a minute | pull K1, then K2 for under a second. If you don't close M within 5 seconds, K1 lets go, the page shows `not_obeyed`, and a new start is refused |
| Open R for 2 seconds and close it. Start again after the rest, and close M | keep K1 and report `running` |
| Press Stop | drop K1. Open M |
| While it runs, open R | drop K1, and stay off when you close it again |
| While it runs, open V and right after it M (no water) | drop K1 and report `supply_fault`. Close V again: it stays off, and a start from the page works after the rest |
| While it runs, open M **and leave it open** (the red button). In a second run, open T and right after it M (a trip) | drop K1, and refuse a start after the rest until you have closed T again and then opened R for 2 seconds |
| Lock it like that again. With M open, take out the one wire that feeds the four switches for 5 seconds, and put it back (a loose 24 V wire) | still refuse a start until you have opened R alone for 2 seconds |
| While it runs, leave M closed and press Stop. Wait 6 seconds, then open M (K1 stuck, and somebody at the red button) | report `not_obeyed`, and refuse a start until you have opened R for 2 seconds |
| While it runs, pull the 24 V | drop K1, and report `mains_on` = 0 from the battery |
| While it runs, switch the receiver off | drop K1 after 15 minutes. Set `link_loss_min` to 3 for this test, and back again |
| While it runs, press the XIAO's reset button | drop K1 within about a second, and stay off |

**If any of these fails, do not connect it to a pump.**

## Fitting it

**Choose the place first.** A dry indoor wall within 10 m of the pump panel, below 40 °C and out of the sun, because of the lithium cell. Not inside a metal cabinet, because no radio gets out. In a pump house with spray, put it in a bigger plastic box with a gasket.

1. The electrician switches the supply off, locks it and proves it dead. If there is an old pump panel, its capacitors are discharged too.
2. Screw the case to the wall with **all four** screws, cables downward. Lay both cables in their grooves, and screw a cable bar down on each until it can't be pulled through. The clamp's thin lead comes in through the small hole between them. A cable tie through the tunnel under it holds it.
3. The panel is built and wired as in the diagram. The 24 V wires stay apart from the mains wires, in their own sleeve or duct. The electrician checks with the data sheets that mains and 24 V have protective separation inside K1 to K4, S1 and KM. The clamp closes round a wire with undamaged insulation and one more sleeve made for 230 V, and its lead runs in such a sleeve too, away from all mains terminals.
   With a meter and no power, S1's four contacts are checked in all three positions: Local closes only 13-14, Remote closes the other three, Off closes none. With S1 on Off, the green button's two terminals are open until it is pressed.
4. F1 is set to the current on the motor's plate, never above it. KV's delay is set longer than the pump takes to start, because starting pulls the voltage down.
5. **Nobody is in the well or tank, the signs of step 6 are up, and the selector is on Off.** The electrician tests the protection: live and neutral are not swapped, the earth is good from the pump and the box to the supply, the pump and its cable have good insulation, and the earth-leakage protection trips by its button and with a tester.
6. The warning signs go on the pump, the panel and the well.
7. **Isolate, lock, prove dead, and discharge the capacitors.** Take the two wires to the capacitor box off at F1 (4 and 6) and insulate their ends. No capacitor box? Then take the pump's wires off there. Close the panel, switch on, and try the control circuit on Local, Off and Remote: green, red, F1's test button, emergency stop, LL's and KV's contact, start and stop from the page. The green button must do nothing on Off, and nothing on Remote while the page has not started the pump. **On Local, press red and let go: the contactor must stay out until green is pressed.** **Before each of these tests the contactor has to be in.** On Remote, after the red button, the emergency stop or the overload relay, wait 3 seconds, turn the selector to Off for 2 seconds and back, and wait for the rest before you start again. **The last test needs a bridge from R to 24. Isolate, lock and prove dead before you put it in, and again before you take it out. It goes into the unit's own terminal PANEL, never into the panel: the contacts numbered 24 there carry mains.** With the selector on Local and the rest over, press Start on the page: K1 and K2 pull, K2 lets go within a second and K1 after about 5, and the contactor must not pull. If the relays don't pull, the test doesn't count. Take the bridge out.
8. **Isolate, lock, prove dead, and discharge the capacitors.** Connect the wires again. Nobody is in the well or tank. Start it on Local first, and compare the current with the plate. **If it hums and doesn't turn, press the red button within a second or two.** If the electrician can measure it safely, check that the start capacitor's current stops after the start.
9. On Remote with the pump running, press the red button. The pump has to stop, and stay off when you let go. Then wait 3 seconds, turn the selector to Off for 2 seconds and back to Remote, and start again from the page after the rest, because the second test proves nothing on a pump that is already off. Press F1's test button: the pump has to stop, and the page has to show **`tripped`**. Reset F1, **and then** turn the selector to Off for 2 seconds and back.
10. Do the steps under [Dry running](#dry-running).

**Before you turn the selector from Remote to Local, stop the pump.** Turned quickly, the contactor may not drop out, and the pump runs on without the unit's limits.

Press the test button of the earth-leakage protection every few months, as its maker says.

**Once a year,** by the electrician: repeat steps 5 and 9. With the pump stopped, press the green button with the selector on Off, and then on Remote: the pump must not start. Turn the selector to Local, press the red button and let go: the pump must stay off until green is pressed. **Start it on Local, and make the emergency stop, KV and LL open, one after the other, as their makers say: the pump has to stop each time.** Then stop the pump by the page, and

- isolate, lock off, prove dead and discharge **first**. Never measure with only the 24 V off: mains is still there.
- measure that K1's contacts 11-14 and 21-24, K2's contact 11-14 and **each of KM's three poles** are open.
- look for swollen or leaking capacitors.

## Setting it up

1. Open the [receiver's](https://github.com/boodskap/lora-receiver) page. Under **Add a motor unit**, enter the unit's number and key. Do that at the receiver, and not over a network you share with others.
2. Give it a name that nobody can mistake, such as "Borewell pump, north field".
3. Fill in the settings. The pump's maker says how often it may start and how long it has to rest. Franklin Electric, for one, allows single-phase borewell motors of 1 to 5.5 HP [100 starts a day](https://audio.manualsonline.com/manuals/mfg/franklin/2007.html?p=6) and wants each run to last at least a minute.

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 60 | Time between reports. A change is told at once |
| `rest_s` | 300 | Least rest between a stop and the next start, in seconds. [Why so long](#the-start-capacitor) |
| `most_starts` | 20 | Most starts in 24 hours |
| `link_loss_min` | 15 | Off after this many minutes without the receiver. **At least 3 times `period_s`**, or it stops by itself with the receiver there. 0 keeps it running: only for a pump that does no harm when it runs on |
| `proof_s` | 5 | The contactor has to follow within this time |
| `max_run_min` | 60 | The longest run, in minutes |
| `normal_ma` | 0 | The pump's usual current in mA. **0 switches the check for running dry off**, so set it: see [Dry running](#dry-running) |
| `dry_percent` | 75 | Below this share of `normal_ma` for 10 seconds, it takes the pump for dry and stops it. Find your own value |

> [!CAUTION]
> **Orders from Boodskap and automatic rules start a pump that nobody is looking at.** Put the warning signs up first. Anybody who can use your Board can start the pump, so be careful whom you invite. A tank that is filled by a rule needs an overflow. Use a `LINK_KEY` of your own in the receiver and the tank's sensor before you set a rule, and fit LL where the well can run dry. The stop on a Board works only if you allowed it, and only while the internet does.

### What it reports

| Name | Meaning |
|---|---|
| `running` | the contactor is in, or the clamp sees more than about 1 A although the contact says off. After a stop it turns to 0 only when that current is gone too. **Missing while `mains_on` is 0**, or while the 24 V wire to the contacts is loose, because the unit can't see the contactor without its 24 V |
| `remote_allowed` | the selector is on Remote |
| `tripped` | the overload relay has tripped, or the control voltage is missing. A pressed emergency stop shows as `running` = 0 only |
| `supply_fault` | the voltage is bad, or the dry-running relay sees no water |
| `not_obeyed` | the pump did not start or stop as told. **Send an electrician.** It stays until a new start works, or the selector was turned |
| `running_dry` | stopped because the current was far too low |
| `refused` | why the last start was refused, as a [number](https://github.com/boodskap/lora-receiver/blob/main/protocol/PROTOCOL.md#orders-to-motor-units) |
| `sensor_fault` | the unit can't read its inputs, or the clamp's wire is broken although `normal_ma` is set. Without `normal_ma`, a missing `current` tells the same |
| `current`, `run_time`, `starts_24h` | amperes in one wire, minutes of this or the last run, starts in the last 24 hours |
| `mains_on` | the unit's 24 V supply is there |

**`running` = 0 does not mean that the pump is safe to touch.**

With a LoRaWAN gateway the unit can report, but it takes no orders there. The change to it restarts the unit, so a running pump stops. Use the home receiver. [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) is for the reports.

## Its battery

It is there to report a power cut. With the supply connected, the XIAO keeps a full pack full, but charges with only about 50 mA. **To charge it the first time,** press the button at the pack's end, lift that end out, and plug a USB-C charger into the pack. It takes two to three hours. The unit listens all the time, so without its supply a full pack lasts a week or so by our estimate, not months.

> [!WARNING]
> - Charge where you can see it, on a hard surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Do not use a swollen, dented or unprotected cell. A cell that is kept full for years in a warm room can swell, so look at it once a year.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## Limits and cautions

- **The unit protects nothing by itself.** Overload relay, breaker, earth connection, earth-leakage protection, voltage relay and dry-running relay do their work without it. The check for running dry and the time limits are extras.
- **The stop order needs radio.** The receiver repeats it for a minute. If there is no answer, go there.
- **A pump that is started by hand on Local** runs without the unit's limits: no rest, no longest run, and no check of the current. Only F1, KV and LL watch it.
- **It doesn't know how full the tank is.** Only a rule with a [tank sensor](https://github.com/boodskap/tank-sensor), or `max_run_min`, stops the pump by itself when the tank is full. Keep the overflow pipe free in any case.
- **The rest time, the count of starts and the memory of the red button** begin again after the unit itself restarts, for example without its battery.
- `RESET_AT_MOTOR` in [`config.h`](firmware/pump_starter/config.h) keeps the page from starting after the red button, a trip, or a start or stop that was not obeyed. Leave it on.
- **Privacy.** Orders and reports are signed, so they can't be forged without the key, but they are not encrypted.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the motor control unit and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 220 x 195 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This is a proof of concept. A company that takes it further should at least do this:

**Test what is only calculated**
- Hold and release times of the permit circuit at 0 to 60 °C, with every single part opened and shorted, one at a time.
- Running dry with real pumps, and how well the current shows it at 190 to 250 V.
- Thousands of starts with real contactors, capacitor boxes and pumps from 0.5 to 3 HP, and radio range beside running motors and drives.
- Surges, bursts and induced voltage on 10 m of panel cable, and swapped or shorted wires at every terminal.
- Heat in the closed case, and pull on the cables with a scale after weeks at 40 °C.

**Improve**
- Measure the voltage too. Power shows a dry single-phase pump far better than current alone.
- Two permit relays with forced-guided contacts that are checked against each other before each start.
- One certified radio module on the board, signed updates by radio, and keys in a secure element.
- A DIN rail housing with an outside antenna, plug-in terminals, and a supply on board from a certified module.
- A record of who started what, and a second confirmation for starts from far away.

**Ask a test lab about**
- A risk assessment for the machine (ISO 12100) and its control circuit (IEC 60204-1). Whether a remote start is allowed at all depends on the machine.
- Control gear and electronic equipment: IEC 60947-5-1, IEC 62368-1 or IEC 61010-1, and electromagnetic compatibility for industry (IEC 61000-6-2 and -6-4).
- The pump panel as a whole: IEC 61439 for low-voltage assemblies, and IEC 60335-2-41 for household pumps.
- India's quality control orders for switchgear, pumps and machinery, which have changed several times. Ask BIS for today's state.
- The lithium cell: IEC 62133-2, with BIS registration in India, and UN 38.3 for transport.
- Equipment type approval of the radio by India's WPC, and the rules of every other country of sale.

This list comes from general knowledge of such products. It is a start for that talk, and not a statement of which rules apply.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/pump_starter`](firmware/pump_starter) | The program. `motor_logic.h` decides when the pump may run, `panel.h` reads the board. `sensor_node.h`, `sensor_link.h`, `order_node.h`, `own_key.h` and `order_link.h` are shared and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | The control unit, the same as in the [Motor Starter Add-on](https://github.com/boodskap/motor-starter-addon): STL, 3MF and STEP files, the source of the 3D model in `source`, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
