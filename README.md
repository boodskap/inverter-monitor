# Inverter Battery Monitor

A battery monitor for the big lead-acid battery of a home inverter, which you can print and build yourself. It warns when the battery runs low in a power cut, gets hot, is overcharged or no longer gets charged.

| Closed, with the probe holder | Battery pack tipped out to charge |
|---|---|
| ![The monitor closed, next to the holder for its temperature probe](docs/images/closed.png) | ![The monitor's own battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 83 × 90 × 24 mm. The two cables, which leave the far side, are not drawn.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.**

> [!CAUTION]
> **An inverter battery can deliver hundreds of amps and gives off hydrogen, which explodes.** A spanner or a ring across its terminals can burn you badly or set it off, and its acid harms eyes and skin. An experienced person, such as an inverter or battery technician, fits the leads to the battery. Beginners and interns may build and test the unit on the table, but not that part.

## What it does

- **Beeps by itself.** The receiver and the Wi-Fi may be off in a power cut, so the monitor decides and beeps on its own battery.
- **Shows the battery's voltage and temperature** every 15 minutes, and early when a power cut starts or ends or when something is wrong.
- **Knows one 12 V battery from a 24 V pair** by itself.
- **Notices its own faults,** such as a blown fuse, a loose or swapped lead, or a probe that stopped answering. It then says so instead of showing a wrong reading.
- **Only looks.** It cannot switch or charge anything, and it never touches the inverter's mains output.
- **Runs for a long time on one charge.** Its battery pack snaps out and charges from a USB-C charger. [More below](#battery-of-the-monitor).
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform. It can also report to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  B[Inverter battery] -- fused leads --> M[Battery monitor]
  T[Temperature probe] --> M
  M --> Z[Its own beeper]
  M -- LoRa --> R[Home receiver]
  M -- LoRaWAN --> G[Gateway and network server]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

### Where it may be used

| Yes | No |
|---|---|
| One 12 V lead-acid inverter battery | 36 V, 48 V or larger banks: the fuses are made for 32 V |
| Two of them in series, 24 V | Lithium batteries: they need other limits |
| Inverters whose maker says that the battery is **isolated from the mains** | Transformerless and some solar hybrid inverters, whose battery terminals can carry mains voltage. If you can't find out, don't fit it |

## How it fits together

![Cutaway of the monitor on a wall, with its fused leads on the battery's terminals and its probe on the battery's side](docs/images/cutaway.png)

![Exploded view of the monitor with every printed part and board named](docs/images/exploded.png)

The pictures are drawn from the 3D model. The leads and the battery are drawn much shorter than they are, small details on the bought boards are simplified, and the magnetic contacts, screws and most wires are not drawn.

## When it warns

All voltages are for one 12 V battery. The monitor halves a 24 V pair's voltage first.

| What | First setting | Beeps |
|---|---|---|
| Hot: the battery's side above 50 °C | for 5 minutes | 4 |
| Overcharged: above 15.5 V | for 1 hour | 4 |
| Low: below 11.5 V | for 5 minutes | 3 |
| Not charged: never above 12.4 V | for 24 hours | 2 |
| Fault: no sensible voltage, or no answer from the probe | 3 readings, about 3 minutes | 1 |

It beeps every minute for ten minutes. After that, 3 and 4 beeps come every ten minutes, and 1 and 2 beeps every six hours.

These limits are our choices for an ordinary flooded or tubular battery. **Go by your battery's manual where it says something else.** An equalizing charge, which some inverters do now and then, can go above 15.5 V for hours and will set off the warning.

> [!WARNING]
> **What to do at 4 beeps:** keep flames, cigarettes and sparks away, and open doors and windows. Switch the charger off at a switch away from the battery, and do not pull leads off the battery, because that can spark. If the battery is swollen, hissing or smells of rotten eggs, leave the room and call a technician.

## Parts and cost

About **₹3,100** for one monitor, before delivery. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| DS18B20 steel probe, 3 m cable ([Robocraze](https://robocraze.com/products/ds18b20-digital-temperature-sensor-probe-with-3m-waterproof-cable-7semi)) | 305 |
| 2 × inline waterproof holder for a blade fuse ([Probots](https://probots.co.in/waterproof-inline-medium-blade-fuse-holder-10-awg-wire-heavy-duty-40a-current-rating-for-automotive-solar-robotics.html)) | 274 |
| 2 × 1 A blade fuse, rated 32 V DC, from a known maker such as Littelfuse, and spares | 20 (est.) |
| 2 × ring lug to fit your battery's bolts | 30 (est.) |
| 3 m two-core cable, red and black in one round sheath, up to 4.2 mm thick | 60 (est.) |
| 2 × 220 kΩ and 1 × 33 kΩ metal film resistors, 1%; 10 kΩ, 4.7 kΩ; 1N4148 diode; 100 nF capacitor; a piece of perfboard | 40 (est.) |
| Active buzzer board, 3.3 to 5 V ([Robocraze](https://robocraze.com/products/active-buzzer-module)) | 25 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| M2.5 × 8 mm screws: 5 pan head (pack, cable bar), 4 countersunk (lid). 4 pan head wall screws, 4 mm thick, with plugs | 40 (est.) |
| About 90 g of PETG or ASA filament | 100 (est.) |
| Wire, heat-shrink tube, foam and mounting tape, cable ties, epoxy | 170 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

Do not replace the blade fuses with small glass fuses. Many are not made to break the current that such a battery can deliver.

## Printing

> [!TIP]
> Measure the spring contacts, the charger board, the battery cell and your cables before you print. Their sellers do not state every size. If yours differ, change `contact_l`, `contact_w` and `cable_d` in [`case.part.txt`](hardware/source/case.part.txt), `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt) and `probe_d` in [`probe_holder.part.txt`](hardware/source/probe_holder.part.txt). The pack is made for a cell of 50 × 34 × 10 mm and leaves room above it, because these cells swell a little with age. Do not press in a larger one.

Use PETG or ASA and 0.2 mm layers. Do not use PLA, because the charger gets warm and the latch bends often. The files already lie the right way up: the lid prints with its outside on the bed. Nothing needs supports.

| File in [`hardware/stl`](hardware/stl) | Copies | Walls | Infill |
|---|---|---|---|
| `case.stl` | 1 | **6** | **50%** |
| `lid.stl` | 1 | 4 | 30% |
| `pack_shell.stl` | 1, and 1 for a spare pack | 4 | 30% |
| `pack_cover.stl` | 1, and 1 for a spare pack | 4 | 60% |
| `cable_bar.stl`, `probe_holder.stl` | 1 each | 4 | 100% |

[`inverter_monitor_plate.3mf`](hardware/inverter_monitor_plate.3mf) holds the parts together with these settings, and [`inverter_monitor.step`](hardware/inverter_monitor.step) is for changing them in a CAD program.

The case's settings matter. **In a computer simulation** at 40 °C, a case printed like this and held by all four wall screws carried a brief 60 N (6 kg) pull on the cables 3.9 times over, a 50 N tug on the cables away from the wall 2.2 times over, and a 20 N pull on the lid 8.7 times over. An earlier version with two or three screws fell short. These are estimates and not physical tests, and a poor print can break at about 35 N of such a tug.

> **Downloaded the case before 27 December 2026?** Download and print `case.stl` again. In the older one, two screw heads of the battery pack's cover sat on a bar in the case, so the pack could not click in.

**Print one battery pack first and try its latch,** because its release was calculated and not tried.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

There is also a [PDF to print](docs/wiring_diagram.pdf).

**Leads**, the same for plus and minus, in this order:

ring lug → fuse holder with 1 A fuse → 220 kΩ resistor → two-core cable to the case

Keep the fuse and the resistor within 10 cm of the battery's terminal. Slide heat-shrink tube over the resistor and both its joints, and a second, longer one over that.

**Sense board**, on a small piece of perfboard inside the case:

| Part | Between |
|---|---|
| 33 kΩ | Plus lead and minus lead |
| 1N4148 | Plus lead (the end with the band) and minus lead |
| 10 kΩ | Plus lead and D0 |
| 100 nF | D0 and GND |
| wire | Minus lead and GND |

**The rest:**

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Probe red, black, yellow | 3V3, GND, D7 |
| 4.7 kΩ | Between D7 and 3V3 |
| Buzzer board VCC, GND, I/O | 3V3, GND, D6 |

> [!IMPORTANT]
> **Cut the XIAO's D0 pin before you join the two boards.** By Seeed's board files, the radio board has a 10 kΩ resistor from D0 to 3V3 and a button from D0 to GND. They would make every voltage reading wrong.
>
> 1. D0 is the first pin on the left with the USB socket at the top. Cut it flush with its black strip, so that it can't enter the radio board. If the strip isn't soldered yet, pull that one pin out of it instead.
> 2. Join the boards. With no battery, no USB and nothing else on D0, measure between D0 and 3V3 on the XIAO. If the meter shows about 10 kΩ, the pin still touches.
> 3. Only then solder the D0 wire to the XIAO itself.

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them. Some probes use other wire colors, so check the seller's page.

### Why it is wired like this

- The fuse protects against a lead that is crushed or cut next to the terminal, which could otherwise burn. The resistor after it lets less than 0.2 mA through, even with the cable shorted, so the 3 m of cable carry no dangerous current.
- With a resistor in **both** leads, neither end of the cable can short the battery, whichever way round it is.
- With swapped leads, the diode holds the board's input at about −0.6 V. The monitor then reports a fault, and nothing should be harmed. This is calculated and not yet tried.
- 14.33 V at the battery make 1 V at the pin.

The resistors do **not** make the monitor safe on a battery that is connected to the mains.

## Circuit board

The pictures of the board are [at the top of this page](#inverter-battery-monitor).

This board replaces the wiring inside the case: the sense board, the buzzer board and the loose resistors. The radio boards are the same bought ones, and the program does not change. **The fuses and the 220 kΩ resistors stay in the leads, at the battery's terminals.** The hand wiring above is the other way to build the monitor.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/inverter_monitor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

| In [`hardware/pcb`](hardware/pcb) | For |
|---|---|
| `inverter_monitor.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | Changing the board in KiCad 9 |
| [`inverter_monitor_gerbers.zip`](hardware/pcb/fabrication/inverter_monitor_gerbers.zip) | The board maker. Order 2 layers, 1.6 mm, lead-free finish |
| [`inverter_monitor_parts_list.csv`](hardware/pcb/fabrication/inverter_monitor_parts_list.csv), [`inverter_monitor_placement.csv`](hardware/pcb/fabrication/inverter_monitor_placement.csv) | Having the small parts fitted. Choose the shop's part numbers yourself, and check each part's direction in the maker's preview |
| [`inverter_monitor_schematic.pdf`](hardware/pcb/fabrication/inverter_monitor_schematic.pdf), [`inverter_monitor_assembly_drawing.pdf`](hardware/pcb/fabrication/inverter_monitor_assembly_drawing.pdf) | Building and reviewing |

What is different from the hand wiring:

- **You don't cut the D0 pin.** The board doesn't join D0 to the radio board. Never plug the radio board straight onto the XIAO when you use this board.
- A transistor switches a bare 3 V buzzer. Its pin is still on when LOW.
- A MOSFET protects the XIAO against a reversed lithium cell. Check the polarity with a meter all the same.

| Plug | Type | For |
|---|---|---|
| BATTERY, LIPO | JST PH, 2 pins | The monitor's own battery pack, from the spring contacts in the case |
| LEADS | JST XH, 2 pins | The two-core cable from the **fused** leads. Never connect it without the fuses and the 220 kΩ resistors |
| PROBE | JST XH, 3 pins | The temperature probe: 3V, D (data), G (ground) |

**Assembly:**

1. Solder the small parts, or have the board maker do it, and then the buzzer and the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with these wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them short.
3. Solder two rows of 7 pins for the radio board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Give it power from USB first, without the lithium cell and with nothing on LEADS. Load the program. Then take USB off, check the pack's polarity with a meter, and plug it in.
6. Cut all soldered pins under the board to 2 mm or less. Lay the board on the case's four posts and hold it with four **M2 × 5 mm** screws. Longer ones can come through the floor. The two wall screw holes stay free beside it.

The plugs' crimped ends have to be on the cables before the leads go anywhere near the battery. The computer found no part of the board in the way in the case. The heights of the radio board's socket (8.5 mm) and pins are our estimates, and leave about 1 mm under the lid, so measure a kit before you order boards. Also compare the buzzer's pin spacing (7.6 mm) and the SS8550's pin order (1 base, 2 emitter, 3 collector) with the parts you buy.

## Loading the firmware

The program loads from the Arduino IDE over USB-C, **before the leads go anywhere near a battery**. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0** and **OneWire 2.3.8**. OneWire prints a "fallback mode" warning for this board, which is expected.
3. Open `firmware/inverter_monitor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

It should beep once when it starts. If it beeps all the time instead, your buzzer board works the other way round: change `BUZZER_ON` in `config.h` to `HIGH`.

> [!WARNING]
> Never connect USB to the XIAO while the leads are on the inverter battery. That would join the battery's circuit to your computer's. The case has no USB opening for this reason.

## Putting it together

![Inside of the case: buzzer and sense board on the left, radio on the right, cable clamp at the far wall](docs/images/inside.png)

Finish all the soldering before the LiPo cell goes in.

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Bring the two-core cable in through the hole marked BATT and the probe's cable through TEMP. Lay them in the grooves, and screw the cable bar down on them until neither can be pulled through.
3. With the circuit board, follow [its assembly steps](#circuit-board) instead of this one. By hand: cut the D0 pin and check it as described under [Wiring](#wiring). Solder everything as in the wiring diagram and insulate every joint. Stick the radio to the floor with foam tape. Lay the buzzer board, under the lid's slots, and the sense board level with the tops of the posts, on foam tape about 3 mm thick that does not conduct. Keep the antenna flat along a side wall.
4. Leave the four wall screw holes in the floor free: two are in this part of the case, and two under the pack.
5. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
6. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.
7. Push the probe into its holder until no steel shows, and put a cable tie round the cable in the holder's window.
8. **Mark the leads.** Red goes to plus. Check with the meter, from ring lug to sense board, that each lead is the one you think it is. With a fuse in, it should show about 220 kΩ.

## Testing it on the table

Use an adjustable bench supply with its current limit set to 0.1 A, and not a battery. Leave the lid off and connect the ring lugs to the supply.

| Do this | It should |
|---|---|
| Set 13.5 V and snap the pack in | beep once, and report about 13.5 V and the room's temperature |
| Set 11.0 V | beep 3 times after about 5 minutes |
| Go back to 13.5 V | stop |
| Take one fuse out | beep once within about 4 minutes, and report `sensor_fault` |
| Put it back, and swap the two leads | do the same again. Swap them back |
| Hold the probe's holder in warm water, about 55 °C, in a plastic bag | beep 4 times about 5 minutes after it reads more than 50 °C |

**Set the scale once.** The parts' tolerances add up to about 3%, which is 0.4 V. With 13.5 V on the leads, compare the monitor's reading with a good meter's. New `scale_per_mille` = old value × meter ÷ monitor. For example, 1000 × 13.50 ÷ 13.30 = 1015. Set it on the receiver's web page.

## Fitting it to the battery

**For an experienced person only.** Follow the inverter's and the battery's manuals where they differ from this.

Choose the place first:

- The unit goes on a wall **at least 1.5 m to the side** of the battery, not above it, and not in the same closed cabinet or trolley. Hydrogen rises, and the unit has a buzzer and electronics that are not made for explosive gas. The 1.5 m are our rule of thumb. The battery's maker or your local rules may ask for more.
- The battery's place must be well ventilated in any case.
- Keep the unit out of the sun and below 45 °C, because of its lithium cell, and away from metal sheets, because of its radio.

Then:

1. Screw the case to the wall with **all four** screws. Put the lid on. Snap in the pack.
2. Switch the inverter and its charger off, and then its mains supply. Air the room, and wait for the battery to stop bubbling. Take off rings, watch and chains. Wear eye protection and gloves, and use insulated tools.
3. Take **both 1 A fuses out** of their holders.
4. Measure the battery with a meter: no more than 15 V for one battery or 30 V for a pair. Mark plus and minus.
5. Fit the red lead's ring lug to plus and then the black one's to minus. Cover the other terminal while you work on one. For a 24 V pair, use the two outer terminals and not the link between the batteries. **The inverter's thick cable lug stays directly on the terminal, and the small ring lug goes on top of it, under the nut or washer.** A small lug between them would get very hot at full load. Tighten the bolts as the battery's maker says, and put the terminal covers back.
6. Lay the cable away from the vents and the battery's top, clip it to the wall, and leave no loop to trip over. It must not hang on the terminals.
7. Fix the probe holder to the **side** of the battery, below the lid and flat side in, with tape or a plastic strap round the battery. Keep it off the vents and terminals, and use no metal clip and no solvent glue.
8. Put the two fuses in. Switch the inverter on again. Within a few minutes the receiver should show the voltage that your meter shows.

To take it off: charger off, both fuses out, then the black lead first and the red one after it.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The monitor has its own card there.
2. Give it a name, and change its limits if your battery's manual says so.

It reports every 15 minutes, and within about a minute when a warning or a fault starts or ends, or when the voltage changes by 0.4 V or more per battery:

| Name | Meaning |
|---|---|
| `voltage_mv` | the voltage on the leads in thousandths of a volt: 13500 is 13.5 V. For a 24 V pair it is the whole pair's |
| `temperature_c` | the battery's side |
| `alarm` | hot, overcharged, low or not charged |
| `sensor_fault` | the voltage makes no sense, or the probe does not answer |
| `battery_mv`, `battery_low` | the monitor's **own** battery |

A voltage under load is no exact measure of how much charge is left. Learn from a few power cuts how yours falls.

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 900 | Time between reports |
| `low_mv` | 11500 | Low limit, for one 12 V battery |
| `high_c` | 50 | Hot limit |
| `alarm_delay_min` | 5 | How long low or hot before it warns |
| `scale_per_mille` | 1000 | Corrects the voltage, see [above](#testing-it-on-the-table) |
| `buzzer` | 1 | 0 for no beeps |

Change them on the receiver's web page or over LoRaWAN. You can also do it by USB **with the leads off the battery**: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. The other limits are in [`config.h`](firmware/inverter_monitor/config.h).

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, with the leads off the battery, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"low_mv": 11800}`. `{"link": "receiver"}` goes back to the home receiver.

## Battery of the monitor

**Expected life: about a year on one charge.** This is a calculation and not a measurement. It takes about 3 mAh a day from about 1500 usable mAh, with a reading every minute and a report every 15 minutes. Long warnings, many power cuts, a weak radio link and heat shorten it.

There is no solar panel, because these batteries stand indoors. The monitor does not feed itself from the inverter battery either, because that would need a lead that can deliver real current. To charge:

1. Press the button at the pack's end toward the pack, and lift that end out. The leads stay where they are.
2. Take the pack **to another place, away from the inverter battery**, and plug in a standard USB-C cable and charger. It takes two to three hours.
3. Tabs in first, then press the other end down until it clicks.

The monitor watches nothing while the pack is out. A second pack avoids that gap. The receiver says when the pack is low. When it is empty, the monitor falls silent.

> [!WARNING]
> - Charge where you can see it, on a hard surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Do not use a swollen, dented or unprotected cell.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## Limits and cautions

- **It is a helper and not a safety device.** It does not smell hydrogen, see the acid level, or switch off a charger. Keep to the battery maker's checks and top up the water as usual.
- **One bad battery in a pair can hide.** The monitor sees only the sum. Two monitors, one across each battery, show both.
- **The probe measures the outside.** The inside of the battery can be several degrees hotter, and gets hot earlier.
- **A restart forgets** how long something has lasted. After the pack was out, the 24 hours of "not charged" start again.
- **A pair flatter than 20 V** at the start is taken for one battery until it is charged.
- **You have to hear it.** The beeper is small. Messages need the receiver, its power and your internet, so plug the receiver and the router into an inverter-backed socket.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the inverter and battery monitor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 270 x 270 x 90 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This is a proof of concept. A company that takes it further should at least do this:

**Test what is only calculated**
- Print it, wire it and compare it with a meter from 5 to 33 V, cold and hot.
- Swap, short and cut the leads on a real battery in a test lab, including a short next to the terminal. The battery's possible short-circuit current has to be below what the fuse is rated to break. Littelfuse states 1000 A at 32 V DC for its ATOF blade fuses, and a large battery can exceed that.
- Pull on the cables and the case with a scale, after weeks at 45 °C.
- Measure the battery life, the radio's range and the noise that an inverter puts on the readings.
- Try the warning limits on real tubular, flooded and sealed batteries over some months.

**Improve**
- Replace the hand-made leads with a molded fused cable, and make one circuit board with its own certified radio module, surge protection and coating against acid mist.
- Measure the middle of a 24 V pair, and make a version for 48 V with fuses rated for its charging voltage.
- Correct the charging limits for temperature, and estimate the charge left from voltage, load and time.
- Remind people to top up the water, which these batteries need most.
- Add a watchdog, so that a stuck program restarts by itself, and signed updates by radio.
- Prove the isolation from the mains, or add it, so that it can be used with any inverter.

**Ask a test lab about**
- Installation and ventilation of batteries: IEC 62485-2 (in Europe EN IEC 62485-2).
- Electrical safety of the unit, such as IEC 62368-1 or IEC 61010-1, and electromagnetic compatibility.
- The lithium cell: IEC 62133-2, with BIS registration in India, and UN 38.3 for transport.
- Equipment type approval of the radio by India's WPC, and the rules of every other country of sale.

This list comes from general knowledge of such products. It is a start for that talk, and not a statement of which rules apply.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/inverter_monitor`](firmware/inverter_monitor) | The program. `inverter_monitor.ino` and `battery_logic.h` are about batteries. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model in `source`, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib) and [OneWire](https://github.com/PaulStoffregen/OneWire), which have MIT-style licenses too.
