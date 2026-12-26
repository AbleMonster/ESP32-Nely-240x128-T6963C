# ESP32 – Nely 240x128 LCD (T6963C)

![Status](https://img.shields.io/badge/Status-Work%20in%20Progress-orange)
![Platform](https://img.shields.io/badge/Platform-ESP32-blue)
![Controller](https://img.shields.io/badge/Controller-T6963CFG-green)
![Resolution](https://img.shields.io/badge/Resolution-240x128-blue)
![Interface](https://img.shields.io/badge/Interface-8--bit%20Parallel-purple)

## Overview

This repository documents the reverse engineering, electrical characterization and integration of a Nely NT-G2401281A-FFSESW-NY monochrome graphical LCD module with an ESP32 microcontroller.

The original display module was recovered without its host controller, electrical schematics or complete manufacturer documentation.

The objective is to reconstruct the electrical interface, understand the internal power supply and LCD bias circuitry, and develop a functional ESP32-based display driver using publicly available components and open-source libraries.

All findings are based on physical hardware inspection, component identification, PCB trace analysis, electrical measurements and available component datasheets.

## Project Objectives

- Identify all relevant components and their functions.
- Reconstruct the original connector pinout.
- Analyze the internal negative voltage generation.
- Investigate the LCD bias and contrast control circuitry.
- Characterize the LED backlight.
- Identify the external temperature-dependent component.
- Establish a reliable ESP32 communication interface.
- Develop an open-source Arduino-compatible test firmware.
- Verify graphical rendering and long-term stability.
- Document the complete hardware integration process.

## Project Status

| Investigation | Status |
|---|---|
| Display identification | ✅ Completed |
| LCD controller identification | ✅ Completed |
| SRAM identification | ✅ Completed |
| Digital interface reconstruction | ✅ Completed |
| Connector continuity verification | ✅ Completed |
| Logic supply verification | ✅ Completed |
| Negative voltage generation | ✅ Completed |
| LCD bias resistor network | ✅ Completed |
| Contrast control analysis | 🟡 In progress |
| LED backlight characterization | 🟡 In progress |
| Temperature sensor identification | 🟡 In progress |
| ESP32 GPIO assignment | ✅ Planned |
| Logic-level compatibility | 🟡 Under evaluation |
| Initial test firmware | 🟡 Prepared |
| Hardware communication test | ⬜ Pending |
| Graphical rendering | ⬜ Pending |
| Long-term stability testing | ⬜ Pending |

## Hardware Specifications

| Parameter | Specification |
|---|---|
| Manufacturer | Nely Tech |
| Model | NT-G2401281A-FFSESW-NY |
| PCB date marking | 201407A |
| Display type | Monochrome graphical LCD |
| Resolution | 240 × 128 pixels |
| Total pixels | 30,720 |
| LCD controller | Toshiba T6963CFG |
| Interface | 8-bit parallel, 8080-style |
| External SRAM | 32 KB |
| Logic supply | 5 V |
| Backlight | White LED |
| Main connector | CN1, 20 positions |
| Originally populated contacts | 18 |
| Target platform | ESP32 DevKit V1 |
| Target framework | Arduino |
| Graphics library | U8g2 |

## Hardware Architecture

```mermaid
flowchart TD
    ESP["ESP32 DevKit V1"]
    BUS["8-bit parallel interface"]
    CTRL["Toshiba T6963CFG"]
    RAM["32 KB SRAM"]
    DRV["AVANT LCD drivers"]
    LCD["240 x 128 LCD panel"]
    PSU["5 V power supply"]
    INV["Dual 7660 voltage inverters"]
    Q1["PNP contrast control stage"]
    BIAS["LM324 and LCD bias network"]
    BL["LED backlight"]

    ESP --> BUS
    BUS --> CTRL
    CTRL <--> RAM
    CTRL --> DRV
    DRV --> LCD
    PSU --> CTRL
    PSU --> INV
    INV --> Q1
    Q1 --> BIAS
    BIAS --> DRV
    BL --> LCD
```

The diagram represents the reconstructed functional architecture. Detailed circuit verification is still ongoing.

## Identified Components

| Reference | Component | Function |
|---|---|---|
| U1–U5 | AVANT SDN8080G | LCD driver ICs |
| U6 | JRC 7660 | First voltage inverter |
| U7 | JRC 7660 | Second voltage inverter |
| U8 | Not populated | Optional circuitry |
| U9 | LM324 | Quad operational amplifier |
| U10 | Toshiba T6963CFG | LCD controller |
| U11 | Lyontek LY62256SL | 32 KB static RAM |
| Q1 | Y2 marking | Probable SS8550 PNP transistor |
| X1 | 6.00 MHz | Controller oscillator |
| R1–R6 | Resistor network | LCD bias generation |
| R7 | 2.2 kΩ | Transistor base resistor |
| R17–R18 | 15 Ω each | Backlight resistor network |

Component variants identified exclusively through SMD markings remain subject to further verification.

## Reconstructed Connector Pinout

The following pin assignment was reconstructed through continuity measurements between CN1, the LCD controller, SRAM and associated circuitry.

| CN1 Pin | Signal | Function | Verification |
|---:|---|---|---|
| 1 | FG | Frame ground | Confirmed |
| 2 | GND | Logic ground | Confirmed |
| 3 | VCC | +5 V logic supply | Confirmed |
| 4 | V0 | Contrast control | Partially verified |
| 5 | /WR | Write enable | Confirmed |
| 6 | /RD | Read enable | Confirmed |
| 7 | /CE | Chip enable | Confirmed |
| 8 | C/D | Command / Data | Confirmed |
| 9 | /RESET | Hardware reset | Confirmed |
| 10 | D0 | Data bit 0 | Confirmed |
| 11 | D1 | Data bit 1 | Confirmed |
| 12 | D2 | Data bit 2 | Confirmed |
| 13 | D3 | Data bit 3 | Confirmed |
| 14 | D4 | Data bit 4 | Confirmed |
| 15 | D5 | Data bit 5 | Confirmed |
| 16 | D6 | Data bit 6 | Confirmed |
| 17 | D7 | Data bit 7 | Confirmed |
| 18 | FS1 | Font select | Confirmed |
| 19 | — | Unused in original installation | Unpopulated |
| 20 | — | Unused in original installation | Unpopulated |

### Connector Orientation

When looking at the front of the display with CN1 located at the bottom, pin 1 is on the left.

When looking at the rear PCB with CN1 located at the bottom, pin 1 is on the right.

### Font Selection

FS0 is permanently connected to logic ground on the investigated PCB.

FS1 is accessible through CN1 pin 18.

| FS0 | FS1 | Character size | Characters per line |
|---|---|---|---:|
| LOW | LOW | 8 × 8 | 30 |
| LOW | HIGH | 6 × 8 | 40 |

The initial firmware will use the 8 × 8 configuration.

## Internal Power Supply

The display incorporates two cascaded 7660 charge-pump voltage converters.

These generate the negative supply required for the LCD bias circuitry.

### Verified Voltage Measurements

All voltages were measured relative to CN1 pin 2.

| Measurement point | Measured voltage |
|---|---:|
| CN1 pin 3 | +5.0 V |
| U6 pin 5 | Approximately −5.0 V |
| U7 pin 5 | −14.8 V |

The internal negative voltage generation was successfully verified on physical hardware.

An additional external negative voltage generator is currently considered unnecessary.

## LCD Bias Resistor Network

The LCD bias network consists of the following resistors.

| Reference | Marking | Resistance |
|---|---|---:|
| R1 | 222 | 2.2 kΩ |
| R2 | 222 | 2.2 kΩ |
| R3 | 183 | 18 kΩ |
| R4 | 222 | 2.2 kΩ |
| R5 | 222 | 2.2 kΩ |
| R6 | 0 | 0 Ω |
| **Total** | | **26.8 kΩ** |

The calculated total resistance matches the measured resistance of 26.8 kΩ.

The resistor network is associated with an LM324 quad operational amplifier used in the LCD bias circuitry.

## Contrast Control Investigation

The contrast control circuit has been partially reconstructed through continuity measurements and transistor junction testing.

### Reconstructed Q1 Connections

| Terminal | Connection |
|---|---|
| Base | CN1 pin 4 through R7 |
| Emitter | R6 and LM324 negative supply |
| Collector | U7 negative voltage output |

Q1 carries the SMD marking `Y2` and is consistent with an SS8550-type PNP transistor.

The exact component identification remains unconfirmed.

### Electrical Measurements

A controlled test was performed by connecting a 100 kΩ resistor between CN1 pin 4 and logic ground.

| Measurement point | Floating pin 4 | 100 kΩ to GND |
|---|---:|---:|
| CN1 pin 4 | +3.40 V | +0.14 V |
| Q1 base | +3.80 V | +0.15 V |
| Q1 emitter / R6 | +4.85 V | +0.73 V |
| U7 output | −14.80 V | −13.80 V |
| Bias network voltage difference | 0.15 V | 4.27 V |

The measured response demonstrates that CN1 pin 4 influences the LCD bias circuitry.

The display remained visually blank during this test. The LCD controller had not yet been initialized by a microcontroller.

The floating-input measurements showed discrepancies that require further investigation.

### Remaining Questions

- What is the intended external contrast control circuit?
- What is the permissible voltage range of CN1 pin 4?
- What is the nominal LCD operating voltage?
- How was temperature compensation implemented in the original host system?
- Can the contrast be controlled electronically by the ESP32?

> [!WARNING]
> CN1 pin 4 must not be connected directly to an ESP32 GPIO. The permissible voltage range and external control requirements have not been fully established.

## LED Backlight Investigation

The display includes a separate red and black cable pair connected to the PCB terminals marked `A` and `K`.

The LED backlight has been successfully operated using an external 5 V supply and a series resistor.

### Measurement Results

| Series resistance | LED voltage | Calculated current |
|---:|---:|---:|
| 330 Ω | 2.66 V | 7.09 mA |
| 220 Ω | 2.72 V | 10.36 mA |
| 100 Ω | 2.84 V | 21.60 mA |

The current values were calculated using the measured LED voltage and a nominal 5 V supply.

### Onboard Resistors

R17 and R18 are both marked `150`, corresponding to 15 Ω each.

Their measured combined resistance is approximately 7.5 Ω.

During operation through the external backlight cable, no measurable voltage drop was observed across either resistor.

An external current-limiting resistor was therefore retained for testing.

### Backlight Uniformity

Uneven illumination was observed across the display surface.

Electrical measurements confirmed approximately equal supply voltages at the opposite backlight connections.

| Measurement | Result |
|---|---:|
| Positive connection continuity | 0.3 Ω |
| Negative connection continuity | 0.3 Ω |

Potential explanations include:

- Unequal LED current distribution
- LED aging
- Partial LED failure
- Optical light-guide characteristics
- Operation below the intended nominal current

The root cause has not yet been established.

> [!CAUTION]
> The maximum permissible backlight current remains unknown. The measured operating points are experimental observations.

## Temperature Sensor Investigation

A second electrically isolated red and black cable pair enters the display assembly beneath a white encapsulated area.

The following observations were made:

- Approximately 1.92 kΩ at ambient temperature
- Increasing resistance when warmed
- No direct electrical connection to the LED backlight wiring

These findings are consistent with a positive temperature coefficient (PTC) sensor.

A possible candidate is the KTY81/210 silicon temperature sensor.

| Temperature | KTY81/210 nominal resistance |
|---:|---:|
| 10 °C | 1,772 Ω |
| 20 °C | 1,922 Ω |
| 25 °C | 2,000 Ω |

The exact sensor type and its original purpose remain under investigation.

A possible application is temperature-dependent LCD contrast compensation.

## ESP32 Integration

The selected development platform is an ESP32 DevKit V1 with 30 pins and USB-C connectivity.

The initial implementation uses a write-only 8-bit parallel interface.

### Planned GPIO Assignment

| Display signal | CN1 | ESP32 |
|---|---:|---|
| GND | 2 | GND |
| VCC | 3 | External 5 V |
| V0 | 4 | External contrast circuitry |
| /WR | 5 | GPIO 18 |
| /RD | 6 | +5 V |
| /CE | 7 | GPIO 19 |
| C/D | 8 | GPIO 21 |
| /RESET | 9 | GPIO 22 |
| D0 | 10 | GPIO 13 |
| D1 | 11 | GPIO 14 |
| D2 | 12 | GPIO 25 |
| D3 | 13 | GPIO 26 |
| D4 | 14 | GPIO 27 |
| D5 | 15 | GPIO 32 |
| D6 | 16 | GPIO 33 |
| D7 | 17 | GPIO 23 |
| FS1 | 18 | GND |

The GPIO assignment is currently a proposed configuration.

Hardware verification is pending.

### Logic-Level Compatibility

The ESP32 operates at 3.3 V logic levels, while the T6963CFG operates from a 5 V supply.

According to the Toshiba datasheet, the minimum HIGH input voltage is VDD − 2.2 V.

At a nominal 5 V supply, this corresponds to 2.8 V.

The intended implementation will evaluate the use of 74HCT245 buffers for reliable 3.3 V to 5 V signal conversion.

> [!WARNING]
> ESP32 GPIOs are not 5 V tolerant. Existing test connections to the 5 V supply must be removed from any signal subsequently driven by the ESP32.

## Firmware

The initial firmware is based on the Arduino framework and the U8g2 graphics library.

The selected display constructor is:

```cpp
U8G2_T6963_240X128_F_8080
```

### Initial Firmware Features

- GPIO output verification
- Hardware reset
- LCD initialization
- Full framebuffer operation
- Graphical test patterns
- Text rendering
- Checkerboard pattern
- Animated position indicator
- Runtime counter
- Serial diagnostic output

### Serial Commands

| Command | Function |
|---|---|
| `p` | Sequential GPIO test with LCD disconnected |
| `t` | Start LCD initialization and graphical test |
| `r` | Reinitialize the LCD during an active test |

Serial communication is configured for 115200 baud.

The initial firmware has been prepared. Target compilation and physical display operation remain pending verification.

## Development Hardware

| Equipment | Purpose |
|---|---|
| ESP32 DevKit V1 | Main controller |
| BENNING MM 3 | Electrical measurements |
| ELEGOO power supply module | 5 V and 3.3 V supply |
| 10 kΩ potentiometer | Experimental contrast adjustment |
| Assorted resistors | Current limiting and bias testing |
| KY-040 rotary encoder | Future user interface |
| Breadboard | Prototype assembly |
| Jumper wires | Temporary connections |

## Development Roadmap

### Phase 1 – Hardware Identification

- [x] Identify the display module
- [x] Identify the LCD controller
- [x] Identify SRAM and driver ICs
- [x] Identify power supply components

### Phase 2 – Electrical Reverse Engineering

- [x] Verify connector pinout
- [x] Verify data and control lines
- [x] Verify logic supply
- [x] Verify negative voltage generation
- [x] Reconstruct bias resistor network
- [x] Investigate transistor-based contrast control
- [ ] Determine the required LCD operating voltage
- [ ] Complete contrast circuit reconstruction

### Phase 3 – Peripheral Characterization

- [x] Verify LED backlight operation
- [x] Measure experimental LED operating points
- [x] Identify temperature-dependent resistance
- [ ] Determine nominal backlight current
- [ ] Investigate uneven illumination
- [ ] Confirm temperature sensor characteristics

### Phase 4 – ESP32 Integration

- [x] Select development platform
- [x] Define preliminary GPIO assignment
- [x] Prepare initial firmware
- [ ] Verify logic-level compatibility
- [ ] Verify firmware compilation
- [ ] Perform GPIO output tests
- [ ] Assemble the complete interface
- [ ] Establish LCD communication
- [ ] Render the first graphical test image

### Phase 5 – Functional Validation

- [ ] Full-screen pixel verification
- [ ] Data-line integrity testing
- [ ] Text rendering
- [ ] Graphics rendering
- [ ] Contrast adjustment
- [ ] Refresh rate measurements
- [ ] Power consumption measurements
- [ ] Repeated power-cycle testing
- [ ] 24-hour stability test

### Phase 6 – Future Development

- [ ] Electronic contrast adjustment
- [ ] Temperature-dependent contrast compensation
- [ ] PWM backlight control
- [ ] Rotary encoder menu navigation
- [ ] Wi-Fi connectivity
- [ ] MQTT integration
- [ ] Home Assistant integration
- [ ] Network monitoring dashboard

## Planned Repository Structure

```text
ESP32-Nely-240x128-T6963C/
├── README.md
├── CHANGELOG.md
├── docs/
│   ├── hardware-analysis.md
│   ├── pinout.md
│   ├── power-supply.md
│   ├── contrast-control.md
│   ├── backlight.md
│   ├── temperature-sensor.md
│   └── test-results.md
├── firmware/
│   └── Nely_ESP32/
│       └── Nely_ESP32.ino
├── hardware/
│   ├── schematics/
│   └── wiring/
├── measurements/
├── images/
└── references/
```

## Research Methodology

This project distinguishes between four levels of evidence.

| Classification | Description |
|---|---|
| **Confirmed** | Verified through physical measurements or direct observation |
| **Calculated** | Derived from measured values using electrical formulas |
| **Probable** | Supported by available evidence but awaiting confirmation |
| **Unverified** | Working hypothesis or planned investigation |

Measurements and assumptions will be revised whenever new evidence becomes available.

The objective is to provide reproducible technical documentation for this specific display variant.

## References

- [Toshiba T6963CFG LCD Controller Datasheet](https://www.ims-refacciones-industriales.com/datasheet/T6963CFG.pdf)
- [Lyontek LY62256 SRAM Datasheet](https://www.lyontek.com.tw/pdf/lp/LY62256-3.0.pdf)
- [NJU7660A Voltage Converter Datasheet](https://www.mouser.com/datasheet/2/294/NJU7660A_E-334573.pdf)
- [SS8550 PNP Transistor Datasheet](https://www.hornby-electronic.com/data/watermark/main/20240802/ss8550-sot-23.pdf)
- [NXP KTY81 Temperature Sensor Datasheet](https://www.nxp.com/docs/en/data-sheet/KTY81_SER.pdf)
- [Texas Instruments SN74HCT245](https://www.ti.com/product/SN74HCT245)
- [U8g2 Graphics Library](https://github.com/olikraus/u8g2)
- [U8g2 Display Constructors](https://github.com/olikraus/u8g2/wiki/u8g2setupcpp)
- [ESP32 Arduino Core](https://github.com/espressif/arduino-esp32)
- [Espressif GPIO Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html)

Component datasheets are used as technical references. Exact component variants and circuit configurations remain subject to verification.

## Disclaimer

This is an independent hardware reverse engineering and development project.

The information provided in this repository is based on the specific hardware sample under investigation.

Other PCB revisions, display variants and production batches may differ electrically.

Incorrect wiring, excessive LCD bias voltage, insufficient current limiting or incompatible logic levels may permanently damage the display or microcontroller.

All experimental configurations should be independently verified before use.

This project is not affiliated with Nely Tech, Toshiba, Espressif or any other component manufacturer.

---

**Project status:** Active development and hardware investigation.

**Current milestone:** Establishing functional ESP32 communication and validating LCD contrast control.
