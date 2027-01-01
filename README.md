# ESP32 – Nely 240x128 LCD (T6963C)

![Status](https://img.shields.io/badge/Status-Functional%20Prototype-success)
![Development](https://img.shields.io/badge/Development-Active-orange)
![Hardware](https://img.shields.io/badge/Hardware-V0.0.2-blue)
![Firmware](https://img.shields.io/badge/Firmware-V0.0.7-blue)
![Platform](https://img.shields.io/badge/Platform-ESP32-blue)
![Framework](https://img.shields.io/badge/Framework-Arduino-00979D)
![Build](https://img.shields.io/badge/Build-PlatformIO-orange)
![Controller](https://img.shields.io/badge/Controller-T6963CFG-green)
![Resolution](https://img.shields.io/badge/Resolution-240x128-blue)
![Interface](https://img.shields.io/badge/Interface-8--bit%20Bidirectional-purple)
![RAM Test](https://img.shields.io/badge/RAM%20Test-16%2F16%20PASS-success)

## Overview

This repository documents the reverse engineering, electrical
characterization, hardware reconstruction and ESP32 integration
of a recovered Nely NT-G2401281A-FFSESW-NY monochrome graphical
LCD module.

The original display module was recovered without its host
controller, electrical schematics or complete manufacturer
documentation.

The investigation started on 26 December 2026.

Through physical inspection, PCB trace analysis, component
identification, electrical measurements and experimental firmware
development, standalone operation of the display has been
successfully established.

The current prototype supports bidirectional communication with
the Toshiba T6963CFG LCD controller using an ESP32 DevKit V1.

Text rendering, graphical rendering, display memory access,
hardware reset, manual contrast adjustment and LED backlight
operation have been demonstrated on physical hardware.

The next development stages focus on improving electrical
reliability, transferring the circuit to a soldered prototype
and developing a reusable display driver.

---

## Current Development Status

| Parameter | Status |
|---|---|
| Project started | 2026-12-26 |
| Hardware revision | V0.0.2 |
| Firmware build | V0.0.7 |
| Development stage | Functional prototype |
| Physical assembly | Breadboard |
| Controller communication | Verified |
| Bidirectional data transfer | Verified |
| Controller status scan | 20/20 PASS |
| RAM write/read test | 16/16 PASS |
| Text rendering | Verified |
| Graphics rendering | Verified |
| Manual contrast adjustment | Verified |
| LED backlight | Operational |
| Perfboard prototype | Planning |
| Dedicated PCB | Planned |
| Production qualification | Pending |

> [!IMPORTANT]
> The recovered LCD module is operational.
>
> The current electrical configuration has been verified under
> experimental breadboard conditions.
>
> Permanent hardware integration, electrical qualification and
> long-term stability testing remain outstanding.

---

## Table of Contents

- [Project Objectives](#project-objectives)
- [Technical Documentation](#technical-documentation)
- [Hardware Specifications](#hardware-specifications)
- [Hardware Architecture](#hardware-architecture)
- [Identified Components](#identified-components)
- [Connector Pinout](#connector-pinout)
- [Internal Power Supply](#internal-power-supply)
- [LCD Bias and Contrast Control](#lcd-bias-and-contrast-control)
- [LED Backlight](#led-backlight)
- [Temperature Sensor](#temperature-sensor)
- [ESP32 Integration](#esp32-integration)
- [Hardware Schematic](#hardware-schematic)
- [Firmware](#firmware)
- [Build and Upload](#build-and-upload)
- [Communication Verification](#communication-verification)
- [Display Memory](#display-memory)
- [Test Results](#test-results)
- [Development Hardware](#development-hardware)
- [Perfboard Prototype](#perfboard-prototype)
- [Development Roadmap](#development-roadmap)
- [Repository Structure](#repository-structure)
- [Research Methodology](#research-methodology)
- [Known Limitations](#known-limitations)
- [References](#references)
- [Disclaimer](#disclaimer)

---

## Project Objectives

The primary objective is to establish standalone operation of
the recovered LCD module and develop a reusable ESP32-based
display platform.

The project includes the following objectives.

- Identify relevant PCB components and their functions.
- Reconstruct the original connector pinout.
- Analyze internal negative voltage generation.
- Investigate LCD bias and contrast control circuitry.
- Characterize the LED backlight.
- Identify the external temperature-dependent component.
- Establish bidirectional ESP32 communication.
- Develop Arduino-compatible diagnostic firmware.
- Develop a reusable T6963C display driver.
- Establish graphical rendering capabilities.
- Develop an interactive graphical user interface.
- Investigate electronic brightness and contrast control.
- Develop a permanent hardware implementation.
- Evaluate wireless connectivity.
- Investigate MQTT and Home Assistant integration.
- Verify electrical reliability and long-term stability.
- Provide reproducible technical documentation.

---

## Technical Documentation

Detailed investigation results are maintained in separate
technical documents.

| Document | Description |
|---|---|
| [Hardware Analysis](docs/hardware-analysis.md) | Electrical architecture and functional investigation |
| [Component Identification](docs/component-identification.md) | Integrated circuits and discrete components |
| [Connector Pinout](docs/pinout.md) | Reconstructed connector assignments |
| [Power Supply](docs/power-supply.md) | Logic supply and negative voltage generation |
| [Contrast Control](docs/contrast-control.md) | LCD bias circuitry and functional adjustment |
| [LED Backlight](docs/backlight.md) | Current measurements and illumination behavior |
| [Temperature Sensor](docs/temperature-sensor.md) | Sensor identification and proposed integration |
| [ESP32 Integration](docs/esp32-integration.md) | Electrical interface and GPIO assignments |
| [Test Results](docs/test-results.md) | Test matrix, measurements and technical findings |
| [Changelog](CHANGELOG.md) | Project development history |

### Electrical Measurement Records

| Measurement category | File |
|---|---|
| Continuity | [continuity.csv](measurements/continuity/continuity.csv) |
| Voltage | [voltage.csv](measurements/voltage/voltage.csv) |
| Resistance | [resistance.csv](measurements/resistance/resistance.csv) |
| Current | [current.csv](measurements/current/current.csv) |

---

## Hardware Specifications

| Parameter | Specification |
|---|---|
| Manufacturer | Nely Tech |
| Model | NT-G2401281A-FFSESW-NY |
| PCB date marking | 201407A |
| Display technology | Monochrome graphical LCD |
| Resolution | 240 × 128 pixels |
| Total pixels | 30,720 |
| LCD controller | Toshiba T6963CFG |
| Interface | 8-bit parallel, 8080-style |
| Communication | Bidirectional |
| External SRAM | 32 KiB |
| Framebuffer size | 3,840 bytes |
| Logic supply | 5 V nominal |
| Negative voltage generation | Integrated |
| Contrast adjustment | External |
| Backlight | White LED |
| Main connector | CN1, 20 positions |
| Originally populated contacts | 18 |
| Secondary connector | CN2, unpopulated |
| LCD driver ICs | 5 × AVANT SDN8080G |
| Frequency reference marking | 6.00 MHz |
| Development platform | ESP32 DevKit V1 |
| Development framework | Arduino |
| Build system | PlatformIO |
| Display driver | Custom direct controller implementation |

---

## Hardware Architecture

The display incorporates its own LCD controller, external SRAM,
LCD driver circuitry, negative voltage generation and bias
control circuitry.

The ESP32 provides host communication and application control.

```mermaid
flowchart TD
    USB["USB-C"]
    ESP["ESP32 DevKit V1"]
    BUS["Bidirectional 8-bit data bus"]
    CTRL["Toshiba T6963CFG"]
    RAM["32 KiB SRAM"]
    DRV["5 × AVANT LCD drivers"]
    LCD["240 × 128 LCD panel"]

    PSU["External 5 V supply"]
    INV["Dual 7660 charge pumps"]
    POT["External contrast trimmer"]
    BIAS["PNP stage and LM324 bias network"]
    BL["LED backlight"]
    RESET["2N2222A reset circuit"]

    USB --> ESP
    ESP <--> BUS
    BUS <--> CTRL
    ESP --> RESET
    RESET --> CTRL
    ESP -->|Control signals| CTRL

    CTRL <--> RAM
    CTRL --> DRV
    DRV --> LCD

    PSU --> CTRL
    PSU --> INV
    INV -->|VEE| POT
    POT -->|V0| BIAS
    INV --> BIAS
    BIAS --> DRV

    PSU -->|10 Ω series resistor| BL
    BL -->|Illumination| LCD
```

The diagram represents the reconstructed functional architecture.

All external circuits share a common ground reference.

Detailed internal circuit reconstruction remains ongoing.

---

## Identified Components

The following components have been identified on the original
LCD module PCB.

| Reference | Component | Function |
|---|---|---|
| U1–U5 | AVANT SDN8080G | LCD driver ICs |
| U6 | JRC 7660 | First voltage inverter |
| U7 | JRC 7660 | Second voltage inverter |
| U8 | Not populated | Optional circuitry |
| U9 | LM324 | Quad operational amplifier |
| U10 | Toshiba T6963CFG | LCD controller |
| U11 | Lyontek LY62256SL-70LL | 32 KiB static RAM |
| Q1 | Y2 marking | Probable SS8550 PNP transistor |
| Q2 | Not populated | Optional circuitry |
| X1 | 6.00 MHz marking | Controller frequency reference |
| R1–R6 | Resistor network | LCD bias generation |
| R7 | 2.2 kΩ | Transistor base resistor |
| R17–R18 | 15 Ω each | Backlight resistor network |

Component variants identified exclusively through SMD markings
remain subject to further verification.

The reference designators in this section belong to the original
LCD PCB.

The external ESP32 interface schematic uses an independent
reference numbering system.

See [Component Identification](docs/component-identification.md).

---

## Connector Pinout

CN1 is the primary host interface of the recovered LCD module.

Its assignment was reconstructed through physical inspection,
continuity measurements, electrical measurements and functional
controller testing.

### CN1 – Main Connector

| Pin | Signal | Function | Prototype connection |
|---:|---|---|---|
| 1 | FG | Frame ground | NC |
| 2 | GND | Logic ground | Common GND |
| 3 | VDD | Logic supply | External +5 V |
| 4 | V0 | Contrast control | PR1 wiper |
| 5 | WR_N | Write enable | ESP32 D18 |
| 6 | RD_N | Read enable | ESP32 D4 |
| 7 | CE_N | Chip enable | ESP32 D19 |
| 8 | C/D | Command / Data | ESP32 D21 |
| 9 | RESET_N | Hardware reset | ESP32 D22 via Q1 |
| 10 | D0 | Data bit 0 | ESP32 D13 |
| 11 | D1 | Data bit 1 | ESP32 D14 |
| 12 | D2 | Data bit 2 | ESP32 D25 |
| 13 | D3 | Data bit 3 | ESP32 D26 |
| 14 | D4 | Data bit 4 | ESP32 D27 |
| 15 | D5 | Data bit 5 | ESP32 D32 |
| 16 | D6 | Data bit 6 | ESP32 D33 |
| 17 | D7 | Data bit 7 | ESP32 D23 |
| 18 | FS1 | Font selection | GND |
| 19 | BL_IN | Alternative backlight input | NC |
| 20 | VEE | Negative voltage output | Contrast circuit |

CN1 pins 19 and 20 were originally unpopulated.

CN1 pin 20 is now used to supply the external contrast
adjustment circuit.

### Connector Orientation

When looking at the front of the display with CN1 located at
the bottom, pin 1 is on the left.

When looking at the rear PCB with CN1 located at the bottom,
pin 1 is on the right.

### Additional Cable Connections

The custom schematic symbol includes four additional connection
points representing the factory-installed cable pairs.

| Symbol pin | Signal | Wire | Function |
|---:|---|---|---|
| 21 | LED_A | Red | Backlight anode |
| 22 | LED_K | Black | Backlight cathode |
| 23 | TEMP_R | Red | Temperature sensor |
| 24 | TEMP_B | Black | Temperature sensor |

These four connections are separate from CN1.

### CN2 – Secondary Connector

CN2 is an unpopulated 20-position connector footprint.

Parallel connections between CN1 and CN2 have been verified
for pins 2, 3 and 4.

The remaining connections require individual verification.

### Font Selection

FS0 is permanently connected to logic ground on the investigated
PCB.

FS1 is accessible through CN1 pin 18.

| FS0 | FS1 | Character size | Characters per line |
|---|---|---|---:|
| LOW | LOW | 8 × 8 | 30 |
| LOW | HIGH | 6 × 8 | 40 |

The current prototype uses the 8 × 8 configuration.

Changing the firmware memory stride alone does not change
the physical font selection inputs.

See [Connector Pinout](docs/pinout.md).

---

## Internal Power Supply

The display incorporates two cascaded 7660 charge-pump voltage
converters.

These generate the negative supply required for the LCD bias
circuitry and external contrast adjustment.

### Verified Voltage Measurements

All voltages are referenced to CN1 pin 2.

| Measurement point | Measured voltage |
|---|---:|
| CN1 pin 3 – Logic supply | Approximately +5.0 V |
| U6 pin 5 – First inverter | Approximately −5.0 V |
| U7 pin 5 – Initial measurement | −14.8 V |
| CN1 pin 20 – VEE | Approximately −14.2 V |
| CN1 pin 4 – Readable contrast setting | Approximately −12.4 V |

Measurements were recorded under different experimental
conditions.

The internally generated negative voltage is sufficient for
manual contrast adjustment on the investigated display.

An additional external negative voltage generator was unnecessary
for the functional prototype.

### Prototype Power Distribution

| Circuit | Supply |
|---|---|
| ESP32 DevKit V1 | USB-C |
| LCD logic | External 5 V |
| LED backlight | External 5 V through R1 |
| Contrast adjustment | Internal VEE |
| RD_N pull-up | ESP32 3.3 V |
| External 3.3 V rail | Unused |
| Ground | Common |

The external power supply and ESP32 USB supply are operated
independently.

The ESP32 VIN connection remains unused.

See [Power Supply Analysis](docs/power-supply.md).

---

## LCD Bias and Contrast Control

### Internal Bias Resistor Network

| Reference | Marking | Resistance |
|---|---|---:|
| R1 | 222 | 2.2 kΩ |
| R2 | 222 | 2.2 kΩ |
| R3 | 183 | 18 kΩ |
| R4 | 222 | 2.2 kΩ |
| R5 | 222 | 2.2 kΩ |
| R6 | 0 | 0 Ω |
| **Total** | | **26.8 kΩ** |

The calculated total resistance matches the measured resistance
of 26.8 kΩ.

The resistor network is associated with an LM324 quad operational
amplifier used in the LCD bias circuitry.

### Internal Contrast Control Stage

The original LCD PCB contains a transistor-based control stage.

| Terminal | Reconstructed connection |
|---|---|
| Base | CN1 pin 4 through R7 |
| Emitter | R6 and LM324 negative supply |
| Collector | U7 negative voltage output |

The transistor carries the SMD marking `Y2` and is consistent
with an SS8550-type PNP transistor.

The exact component identification remains unconfirmed.

### Initial Electrical Investigation

An early experiment used a 100 kΩ resistor between CN1 pin 4
and logic ground.

| Measurement point | Floating pin 4 | 100 kΩ to GND |
|---|---:|---:|
| CN1 pin 4 | +3.40 V | +0.14 V |
| Q1 base | +3.80 V | +0.15 V |
| Q1 emitter / R6 | +4.85 V | +0.73 V |
| U7 output | −14.80 V | −13.80 V |
| Bias network voltage difference | 0.15 V | 4.27 V |

The experiment established that CN1 pin 4 influences the LCD
bias circuitry.

The floating-input measurements contain unresolved discrepancies.

### Functional External Contrast Circuit

Successful display operation was achieved using the internally
generated negative voltage at CN1 pin 20.

| Component | Value |
|---|---|
| PR1 | 100 kΩ trimmer |
| Trimmer marking | W104 |
| R2 | 10 kΩ |
| Negative voltage source | CN1 pin 20 |
| Contrast input | CN1 pin 4 |
| Reference | GND |

The external circuit uses the following connections.

| Connection | Destination |
|---|---|
| PR1 upper terminal | GND |
| PR1 lower terminal | R2 |
| R2 opposite terminal | CN1 pin 20 |
| PR1 wiper | CN1 pin 4 |

### Experimental Contrast Results

| Contrast voltage V0 | Observation |
|---:|---|
| Approximately 0 V | No visible content |
| −9.7 V | No visible content |
| −11.1 V | Faint display content |
| −12.4 V | Satisfactory readability |

The successful adjustment established that the previously blank
display required a sufficiently negative contrast control voltage.

Visible text and graphics were subsequently confirmed.

> [!WARNING]
> CN1 pin 20 supplies a negative voltage.
>
> CN1 pins 4 and 20 must never be connected directly to ESP32
> GPIO or ADC inputs.
>
> The measured −12.4 V operating point applies to this specific
> display sample. The permissible adjustment range remains
> unconfirmed.

See [Contrast Control](docs/contrast-control.md).

---

## LED Backlight

The display includes a separate red and black cable pair connected
to the PCB terminals marked `A` and `K`.

The backlight is supplied independently from the LCD logic
interface.

### Current Prototype Configuration

| Parameter | Configuration |
|---|---|
| Supply | External +5 V |
| Series resistor | R1, 10 Ω |
| Positive connection | Red LED_A cable |
| Negative connection | Black LED_K cable |
| CN1 pin 19 | Disconnected |
| Brightness control | Fixed |
| PWM control | Pending |

### Experimental Measurement Results

| Series resistance | LED voltage | Estimated current |
|---:|---:|---:|
| 330 Ω | 2.66 V | 7.09 mA |
| 220 Ω | 2.72 V | 10.36 mA |
| 100 Ω | 2.84 V | 21.60 mA |
| 20 Ω | 3.38 V | 46.00 mA |
| 10 Ω | 3.60 V | 61.00 mA |

The initial current estimates were calculated using the nominal
supply voltage and measured LED forward voltage.

The final two current estimates were calculated using directly
measured resistor voltage drops.

### Latest Experimental Operating Point

| Parameter | Value |
|---|---:|
| LED forward voltage | 3.60 V |
| Series resistor voltage drop | 0.610 V |
| Calculated current | 61.00 mA |
| LED electrical power | 219.60 mW |
| Resistor power dissipation | 37.21 mW |

### Onboard Resistors

R17 and R18 are both marked `150`, corresponding to 15 Ω each.

The parallel combination provides a nominal equivalent
resistance of 7.5 Ω.

This resistor network is associated with the alternative
backlight supply through CN1 pin 19.

The factory-installed external A/K cable bypasses this resistor
network.

### Backlight Uniformity

Uneven illumination was observed across the display surface.

Electrical measurements confirmed continuity between the
opposite backlight connections.

| Measurement | Result |
|---|---:|
| Positive connection continuity | 0.3 Ω |
| Negative connection continuity | 0.3 Ω |

Potential explanations include:

- Unequal LED current distribution.
- LED aging.
- Partial LED failure.
- Optical light-guide characteristics.
- Operation below the intended nominal current.

The root cause remains unconfirmed.

> [!CAUTION]
> The maximum permissible continuous backlight current remains
> unknown.
>
> Additional voltage losses have been observed within the
> temporary breadboard assembly.
>
> The measured 10 Ω configuration must be reassessed when
> transferring the circuit to permanent low-resistance wiring.

See [Backlight Analysis](docs/backlight.md).

---

## Temperature Sensor

A second electrically isolated red and black cable pair enters
the display assembly beneath a white encapsulated area.

The following observations were made:

- Approximately 1.92 kΩ at ambient temperature.
- Increasing resistance when warmed.
- No direct electrical connection to the LED backlight wiring.

These findings are consistent with a positive temperature
coefficient sensor.

Possible candidates include the KTY81/210 and KTY81/220.

### Reference Resistance Characteristics

| Temperature | KTY81/210 nominal resistance |
|---:|---:|
| 10 °C | 1,772 Ω |
| 20 °C | 1,922 Ω |
| 25 °C | 2,000 Ω |

The exact sensor type and its original purpose remain under
investigation.

### Proposed ESP32 Integration

| Parameter | Proposed configuration |
|---|---|
| ADC input | D34 |
| Supply | ESP32 3.3 V |
| Reference resistor | 2.2 kΩ |
| Measurement method | Voltage divider |
| Calibration | Pending |
| Integration status | Planned |

A possible application is automatic temperature-dependent
LCD contrast compensation.

The sensor remains disconnected in hardware revision V0.0.2.

See [Temperature Sensor](docs/temperature-sensor.md).

---

## ESP32 Integration

The current prototype uses an ESP32 DevKit V1 with 30 pins
and USB-C connectivity.

### Development Board

| Parameter | Specification |
|---|---|
| Board | ESP32 DevKit V1 |
| Processor | ESP32-D0WD-V3 |
| Silicon revision | 3.1 |
| CPU | Dual-core Xtensa |
| CPU frequency | 240 MHz |
| Crystal frequency | 40 MHz |
| Flash memory | 4 MB |
| USB interface | CP2102 |
| Logic voltage | 3.3 V |
| Supply | USB-C |
| GPIO connections used | 13 |

### Bidirectional Data Bus

Each data line uses an individual series resistor and an
ESP32-side pull-down resistor.

| Signal | CN1 | ESP32 | Series 5 kΩ | Pull-down 10 kΩ |
|---|---:|---|---|---|
| D0 | 10 | D13 | R7 | R8 |
| D1 | 11 | D14 | R9 | R10 |
| D2 | 12 | D25 | R11 | R12 |
| D3 | 13 | D26 | R14 | R13 |
| D4 | 14 | D27 | R16 | R15 |
| D5 | 15 | D32 | R18 | R17 |
| D6 | 16 | D33 | R20 | R19 |
| D7 | 17 | D23 | R22 | R21 |

During LCD read operations, the resistor network reduces
the voltage presented to the ESP32 inputs.

The nominal unloaded divider calculation is:

$$
V_{ESP32} = V_{LCD} \times \frac{10\,000}{5\,000 + 10\,000}
$$

For a 5 V LCD output:

$$
V_{ESP32} \approx 3.33\ V
$$

Approximately 3.04 V was measured on selected HIGH data lines
during static LCD status reading.

The firmware dynamically switches the ESP32 data bus between
input and output operation.

### Control Signals

| Signal | CN1 | ESP32 | External circuit |
|---|---:|---|---|
| WR_N | 5 | D18 | R23, 1 kΩ |
| RD_N | 6 | D4 | R5, 1 kΩ |
| CE_N | 7 | D19 | R24, 1 kΩ |
| C/D | 8 | D21 | R25, 1 kΩ |
| RESET_N | 9 | D22 | Q1 reset circuit |

RD_N additionally uses R6, a 10 kΩ pull-up connected to
the ESP32 3.3 V supply on the LCD side of R5.

### Hardware Reset

The LCD hardware reset is controlled through an external
2N2222A NPN transistor.

| Component | Function |
|---|---|
| Q1 | 2N2222A NPN transistor |
| R3 | 1 kΩ base resistor |
| R4 | 100 kΩ base pull-down |
| Collector | CN1 pin 9 |
| Emitter | GND |
| Control input | ESP32 D22 |

The transistor inverts the ESP32 reset control signal.

| ESP32 D22 | LCD RESET_N | Function |
|---|---:|---|
| LOW | Approximately 4.88 V | Reset inactive |
| HIGH | Approximately 0.04 V | Reset active |

### Logic-Level Compatibility

The ESP32 operates at 3.3 V logic levels.

The LCD controller operates from a nominal 5 V supply.

The current passive interface has successfully demonstrated
bidirectional communication under experimental conditions.

The resistor network provides voltage reduction during LCD
read operations. It does not actively increase ESP32 output
voltages during LCD write operations.

Worst-case logic thresholds, component tolerances, signal timing
and power sequencing require additional verification.

> [!WARNING]
> ESP32 GPIO inputs must be protected against excessive voltage.
>
> Do not connect the 5 V LCD data outputs directly to the ESP32.
>
> The current resistor-based interface remains an experimental
> prototype configuration.
>
> Successful communication does not establish worst-case
> electrical compatibility.

See [ESP32 Integration](docs/esp32-integration.md).

---

## Hardware Schematic

### Hardware Revision V0.0.2

The current hardware test schematic was developed using
EasyEDA Pro.

The schematic documents the functional breadboard configuration.

- [Hardware Test Setup V0.0.2 – PDF](hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.pdf)
- [Hardware Test Setup V0.0.2 – PNG](hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.png)

![ESP32 Nely Hardware Test Setup V0.0.2](hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.png)

### Schematic Revision History

| Revision | Description |
|---|---|
| V0.0.1 | Initial experimental hardware setup |
| V0.0.2 | Functional bidirectional prototype |

The current schematic includes:

- ESP32 DevKit V1.
- Custom Nely LCD symbol.
- External power supply.
- Bidirectional data bus.
- Digital control signal conditioning.
- Hardware reset transistor.
- Negative contrast adjustment.
- LED backlight supply.
- Separate temperature sensor connections.
- Electrical operating notes.
- Prototype validation information.

The schematic represents the experimental hardware configuration.

A production PCB has not yet been developed.

---

## Firmware

### Current Development Build

**V0.0.7 – Hardware Diagnostic Firmware**

The firmware is implemented in C++ using the Arduino framework
and PlatformIO.

The current implementation communicates directly with the
Toshiba T6963CFG through its parallel host interface.

No external graphics library is required for the current
diagnostic implementation.

### Firmware Files

| File | Purpose |
|---|---|
| [platformio.ini](firmware/Nely_ESP32/platformio.ini) | Build and upload configuration |
| [pins.h](firmware/Nely_ESP32/include/pins.h) | GPIO definitions and signal polarity |
| [main.cpp](firmware/Nely_ESP32/src/main.cpp) | Diagnostic firmware |

### Implemented Features

- Hardware reset.
- Parallel bus direction switching.
- Bidirectional controller communication.
- Command transmission.
- Parameter transmission.
- Controller status reading.
- Repeated status scanning.
- Continuous status monitoring.
- Static bus diagnostics.
- Display memory write/read testing.
- LCD controller initialization.
- Text mode.
- Graphics mode.
- Horizontal test bars.
- Checkerboard test patterns.
- Graphics memory fill.
- Graphics memory clear.
- Display disable.
- Serial command interface.

### Serial Commands

| Command | Function |
|---|---|
| `help` | Display available commands |
| `idle` | Set the interface to idle |
| `reset` | Perform hardware reset |
| `status` | Read controller status |
| `scan` | Perform 20 status reads |
| `read` | Establish static status read |
| `bus` | Display data bus input levels |
| `monitor` | Start continuous monitoring |
| `stop` | Stop continuous diagnostics |
| `ram` | Execute RAM write/read test |
| `init30` | Initialize 30-column configuration |
| `init40` | Initialize experimental 40-column configuration |
| `text` | Render text |
| `text40` | Render experimental 40-column text |
| `fill` | Fill graphics memory |
| `clear` | Clear graphics memory |
| `bars` | Render horizontal bars |
| `bars40` | Render bars using experimental 40-byte stride |
| `checker` | Render checkerboard pattern |
| `off` | Disable display output |

Serial communication is configured for 115200 baud.

### Recommended Diagnostic Sequence

With the complete hardware interface connected and powered,
the following commands can be executed individually.

```text
reset
status
scan
ram
init30
text
bars
checker
clear
```

Inspect the serial output and display response after each
command.

The RAM diagnostic overwrites the designated test memory
locations.

---

## Build and Upload

### Development Environment

| Parameter | Configuration |
|---|---|
| IDE | Visual Studio Code |
| Build system | PlatformIO |
| PlatformIO Core | 6.2.0 |
| Platform | espressif32@6.12.0 |
| Board | esp32doit-devkit-v1 |
| Framework | Arduino |
| Upload protocol | esptool |
| Upload speed | 57600 baud |
| Serial monitor | 115200 baud |
| Development host | macOS x86_64 |

### PlatformIO Configuration

```ini
[platformio]
default_envs = esp32devkit

[env:esp32devkit]
platform = espressif32@6.12.0
board = esp32doit-devkit-v1
framework = arduino

monitor_speed = 115200
upload_speed = 57600

build_flags =
    -Wall
    -Wextra
```

### Open the Firmware Project

Open the following directory as a PlatformIO project in
Visual Studio Code.

```text
firmware/Nely_ESP32/
```

### Build

From the repository root:

```bash
cd firmware/Nely_ESP32
pio run -e esp32devkit
```

### Detect Connected Devices

```bash
pio device list
```

### Upload

```bash
pio run -e esp32devkit -t upload
```

### Serial Monitor

```bash
pio device monitor -b 115200
```

On the tested macOS development system, PlatformIO was also
accessible through its managed Python environment.

```bash
~/.platformio/penv/bin/pio
```

The detected CP2102 serial interface was:

```text
/dev/cu.usbserial-0001
```

Serial device names may differ between development systems.

### Development Environment Notes

Initial installation difficulties were encountered with
Espressif 32 platform version 9.0.0.

A working development environment was subsequently established
using version 6.12.0.

An initial firmware upload at 115200 baud failed during flash
programming.

Reducing the upload speed to 57600 baud resulted in a successful
upload and firmware image verification.

The serial monitor remains configured for 115200 baud.

---

## Communication Verification

### Controller Status Register

Successful status register communication was established using
the bidirectional interface.

Observed status values included:

```text
0x23
0xA3
0x2B
```

The controller reported both command and data readiness through
STA0 and STA1 during the successful status scan.

### Status Scan Results

| Parameter | Result |
|---|---:|
| Total reads | 20 |
| Ready responses | 20 |
| All LOW responses | 0 |
| All HIGH responses | 0 |
| Other responses | 0 |
| Result | PASS |

### Display RAM Write/Read Test

The firmware performs a dedicated memory verification test
using 16 individual data patterns.

| Address | Written | Read | Result |
|---|---|---|---|
| 0x0300 | 0x00 | 0x00 | PASS |
| 0x0301 | 0xFF | 0xFF | PASS |
| 0x0302 | 0xAA | 0xAA | PASS |
| 0x0303 | 0x55 | 0x55 | PASS |
| 0x0304 | 0x01 | 0x01 | PASS |
| 0x0305 | 0x02 | 0x02 | PASS |
| 0x0306 | 0x04 | 0x04 | PASS |
| 0x0307 | 0x08 | 0x08 | PASS |
| 0x0308 | 0x10 | 0x10 | PASS |
| 0x0309 | 0x20 | 0x20 | PASS |
| 0x030A | 0x40 | 0x40 | PASS |
| 0x030B | 0x80 | 0x80 | PASS |
| 0x030C | 0x0F | 0x0F | PASS |
| 0x030D | 0xF0 | 0xF0 | PASS |
| 0x030E | 0x33 | 0x33 | PASS |
| 0x030F | 0xCC | 0xCC | PASS |

```text
================================
PASS: 16 / 16
FAIL: 0 / 16
Final status: 0x2B
RAM TEST SUCCESSFUL
================================
```

The test confirms functional communication across all eight
data bits and the tested memory locations.

Complete SRAM integrity testing remains pending.

---

## Display Memory

The LCD module contains 32 KiB of external static RAM.

A complete monochrome framebuffer requires:

$$
\frac{240 \times 128}{8} = 3840\ bytes
$$

### Current Memory Configuration

| Parameter | Value |
|---|---|
| Display resolution | 240 × 128 |
| Character size | 8 × 8 |
| Text columns | 30 |
| Text rows | 16 |
| Text home address | 0x0000 |
| Text area | 30 bytes |
| Text memory size | 480 bytes |
| Graphics home address | 0x0400 |
| Graphics area | 30 bytes |
| Graphics memory size | 3,840 bytes |
| Total external SRAM | 32,768 bytes |

### Memory Allocation

| Address range | Size | Purpose |
|---|---:|---|
| 0x0000–0x01DF | 480 bytes | Text memory |
| 0x0300–0x030F | 16 bytes | Diagnostic RAM test |
| 0x0400–0x12FF | 3,840 bytes | Graphics memory |

The current memory arrangement avoids overlap between the
text, graphics and diagnostic test regions.

Future development may evaluate additional graphics pages,
custom character storage and optimized memory transfers.

---

## Test Results

The project maintains a structured investigation register with
unique test identifiers, evidence classifications and technical
findings.

### Current Test Statistics

| Classification | Count | Percentage |
|---|---:|---:|
| PASS | 30 | 57.69% |
| PARTIAL | 10 | 19.23% |
| OBSERVATION | 2 | 3.85% |
| INCONCLUSIVE | 1 | 1.92% |
| FAIL | 0 | 0.00% |
| PENDING | 9 | 17.31% |
| BLOCKED | 0 | 0.00% |
| **Total** | **52** | **100.00%** |

### Investigation Progress

| Parameter | Value |
|---|---:|
| Registered tests | 52 |
| Tests with recorded results | 43 |
| Tests without recorded results | 9 |
| Recorded result coverage | 82.69% |
| Total technical findings | 21 |
| Open findings | 15 |
| Resolved findings | 4 |
| Findings with workarounds | 2 |

Recorded result coverage describes the investigation register.

It does not indicate overall project completion or production
readiness.

Detailed results are available in the
[Test Results and Investigation Log](docs/test-results.md).

---

## Development Hardware

| Equipment | Purpose |
|---|---|
| ESP32 DevKit V1 | Main controller |
| Nely NT-G2401281A-FFSESW-NY | Display under investigation |
| BENNING MM 3 | Electrical measurements |
| BENNING DUSPOL Digital | Preliminary continuity testing |
| ELEGOO power supply module | External LCD supply |
| 2N2222A | Hardware reset control |
| 100 kΩ W104 trimmer | Manual contrast adjustment |
| Assorted resistors | Signal conditioning and current limiting |
| Breadboard | Experimental assembly |
| Jumper wires | Temporary connections |
| 90 × 70 mm perfboard | Planned soldered prototype |
| KY-040 rotary encoder | Future user interface |

### External Prototype Components

The following table summarizes the external components shown
in hardware revision V0.0.2.

| Reference | Value | Quantity | Function |
|---|---|---:|---|
| R1 | 10 Ω | 1 | Backlight current limiting |
| R2 | 10 kΩ | 1 | Contrast adjustment |
| R3 | 1 kΩ | 1 | Reset transistor base resistor |
| R4 | 100 kΩ | 1 | Reset transistor base pull-down |
| R5 | 1 kΩ | 1 | RD_N series resistor |
| R6 | 10 kΩ | 1 | RD_N pull-up |
| R7–R22 | 5 kΩ | 8 | Data-line series resistors |
| R7–R22 | 10 kΩ | 8 | Data-line pull-down resistors |
| R23–R25 | 1 kΩ | 3 | Control signal series resistors |
| PR1 | 100 kΩ | 1 | Contrast trimmer |
| Q1 | 2N2222A | 1 | Hardware reset transistor |

The schematic contains 25 fixed resistor positions, one trimmer
and one external transistor.

Some 1 kΩ resistor positions were implemented using two
parallel 2 kΩ resistors during breadboard testing.

The component list describes the experimental prototype.

Final component tolerances, power ratings and package selections
remain subject to hardware qualification.

---

## Perfboard Prototype

The next physical development stage involves transferring the
functional breadboard circuit to a soldered perfboard assembly.

A separate planning document has been created in EasyEDA Pro.

| Parameter | Specification |
|---|---|
| Planning document | 02-Perfboard-Prototype |
| Board width | 90 mm |
| Board height | 70 mm |
| Grid spacing | 2.54 mm |
| Grid spacing in inches | 0.1 inch |
| Columns | 31 |
| Rows | 26 |
| Total solder positions | 806 |
| Copper configuration | Individual isolated pads |
| Assembly status | Planning |

### Objectives

- Reduce temporary connection resistance.
- Improve mechanical stability.
- Improve measurement reproducibility.
- Establish permanent component placement.
- Improve power distribution.
- Maintain access to the ESP32 USB connector.
- Maintain access to the contrast adjustment trimmer.
- Prepare the hardware for extended operation testing.
- Establish a reference for future dedicated PCB development.

Electrical measurements will be repeated after assembly.

Particular attention will be given to the LED backlight current,
supply voltage losses and bidirectional data interface.

---

## Development Roadmap

### Phase 1 – Hardware Identification

- [x] Identify the display module.
- [x] Identify the LCD controller.
- [x] Identify SRAM and driver ICs.
- [x] Identify power supply components.
- [x] Identify the LCD bias resistor network.
- [x] Identify the external cable connections.

### Phase 2 – Electrical Reverse Engineering

- [x] Reconstruct the primary connector pinout.
- [x] Verify data and control lines.
- [x] Verify logic supply.
- [x] Verify negative voltage generation.
- [x] Identify CN1 pin 20.
- [x] Reconstruct the bias resistor network.
- [x] Investigate transistor-based contrast control.
- [x] Establish functional manual contrast adjustment.
- [ ] Determine the manufacturer's nominal LCD operating voltage.
- [ ] Complete internal contrast circuit reconstruction.
- [ ] Verify remaining secondary connector assignments.

### Phase 3 – Peripheral Characterization

- [x] Verify LED backlight operation.
- [x] Measure experimental LED operating points.
- [x] Identify the alternative backlight supply connection.
- [x] Identify the temperature-dependent resistance.
- [ ] Determine nominal backlight current.
- [ ] Investigate uneven illumination.
- [ ] Confirm temperature sensor characteristics.

### Phase 4 – ESP32 Integration

- [x] Select the development platform.
- [x] Establish the PlatformIO development environment.
- [x] Define the GPIO assignment.
- [x] Compile the diagnostic firmware.
- [x] Upload the diagnostic firmware.
- [x] Verify serial communication.
- [x] Perform GPIO output tests.
- [x] Assemble the complete interface.
- [x] Verify hardware reset.
- [x] Establish bidirectional communication.
- [x] Read controller status.
- [x] Verify display RAM access.
- [x] Render the first text output.
- [x] Render the first graphical test image.
- [ ] Complete electrical logic-level qualification.

### Phase 5 – Functional Validation

- [x] Verify individual data bits.
- [x] Verify selected RAM locations.
- [x] Verify text rendering.
- [x] Verify graphics rendering.
- [x] Verify manual contrast adjustment.
- [x] Verify integrated backlight operation.
- [ ] Complete full-screen pixel verification.
- [ ] Complete SRAM integrity testing.
- [ ] Measure display refresh performance.
- [ ] Measure total power consumption.
- [ ] Perform repeated power-cycle testing.
- [ ] Verify automatic reset recovery.
- [ ] Perform a 24-hour stability test.

### Phase 6 – Permanent Prototype

- [x] Create the hardware test schematic.
- [x] Establish hardware revision V0.0.2.
- [x] Select a perfboard.
- [x] Create the initial perfboard planning grid.
- [ ] Complete component placement.
- [ ] Complete wiring planning.
- [ ] Assemble the soldered prototype.
- [ ] Repeat electrical verification.
- [ ] Repeat functional display testing.
- [ ] Perform extended stability testing.

### Phase 7 – Display Driver Development

- [ ] Separate the display driver from diagnostic firmware.
- [ ] Implement a reusable T6963C driver.
- [ ] Implement controller timeout handling.
- [ ] Implement automatic communication recovery.
- [ ] Optimize display memory transfers.
- [ ] Implement pixel-level drawing.
- [ ] Implement graphical primitives.
- [ ] Implement bitmap rendering.
- [ ] Implement additional fonts.
- [ ] Implement partial display updates.
- [ ] Evaluate multiple graphics pages.

### Phase 8 – User Interface and Peripherals

- [ ] Electronic contrast adjustment.
- [ ] Temperature sensor integration.
- [ ] Temperature-dependent contrast compensation.
- [ ] PWM backlight control.
- [ ] Rotary encoder integration.
- [ ] Menu navigation.
- [ ] Graphical user interface.
- [ ] Configurable display settings.

### Phase 9 – Wireless Integration

- [ ] Wi-Fi connectivity.
- [ ] MQTT integration.
- [ ] Home Assistant integration.
- [ ] Network monitoring dashboard.
- [ ] Remote configuration.
- [ ] Wireless stability testing.

### Phase 10 – Dedicated PCB Development

- [ ] Finalize electrical requirements.
- [ ] Review logic-level translation.
- [ ] Finalize power supply architecture.
- [ ] Verify component footprints.
- [ ] Establish mechanical dimensions.
- [ ] Develop the PCB layout.
- [ ] Perform electrical and design rule checks.
- [ ] Manufacture an initial prototype.
- [ ] Perform hardware qualification.

---

## Repository Structure

```text
ESP32-Nely-240x128-T6963C/
├── README.md
├── CHANGELOG.md
├── .gitignore
├── docs/
│   ├── backlight.md
│   ├── component-identification.md
│   ├── contrast-control.md
│   ├── esp32-integration.md
│   ├── hardware-analysis.md
│   ├── pinout.md
│   ├── power-supply.md
│   ├── temperature-sensor.md
│   └── test-results.md
├── firmware/
│   ├── experimental/
│   └── Nely_ESP32/
│       ├── platformio.ini
│       ├── include/
│       │   └── pins.h
│       └── src/
│           └── main.cpp
├── hardware/
│   ├── components/
│   ├── schematics/
│   └── wiring/
├── images/
├── measurements/
│   ├── continuity/
│   │   └── continuity.csv
│   ├── current/
│   │   └── current.csv
│   ├── resistance/
│   │   └── resistance.csv
│   └── voltage/
│       └── voltage.csv
├── references/
│   └── datasheets/
└── tests/
    ├── display/
    ├── gpio/
    └── stability/
```

---

## Research Methodology

This project distinguishes between four levels of evidence.

| Classification | Description |
|---|---|
| **Confirmed** | Verified through physical measurements or direct observation |
| **Calculated** | Derived from measured values using electrical formulas |
| **Probable** | Supported by available evidence but awaiting confirmation |
| **Unverified** | Working hypothesis or planned investigation |

The hardware investigation includes:

- Visual PCB inspection.
- Integrated circuit identification.
- Component marking analysis.
- PCB trace inspection.
- Continuity measurements.
- Resistance measurements.
- Semiconductor junction testing.
- DC voltage measurements.
- GPIO verification.
- Controlled electrical experiments.
- Controller communication diagnostics.
- Display memory verification.
- Visual rendering verification.
- Comparison with available component datasheets.

Measurements and assumptions will be revised whenever new
evidence becomes available.

The objective is to provide reproducible technical documentation
for this specific display variant.

---

## Known Limitations

The current prototype has several unresolved technical limitations.

### Electrical

- Passive logic-level conversion requires further qualification.
- Independent power sequencing remains unverified.
- Temporary wiring introduces additional voltage losses.
- Total system current remains uncharacterized.
- The permissible LCD bias voltage range remains unknown.
- The actual controller oscillator frequency remains unmeasured.

### Display

- Uneven backlight illumination.
- Unknown nominal backlight current.
- Unverified continuous backlight operation.
- Incomplete temperature sensor identification.
- Incomplete full-screen pixel verification.

### Firmware

- Diagnostic implementation under active development.
- Complete SRAM verification pending.
- Display refresh performance pending.
- Automatic communication recovery pending.
- Long-term stability testing pending.
- Wireless integration pending.

### Mechanical

- Temporary breadboard assembly.
- Permanent component placement pending.
- Soldered prototype pending.
- Dedicated PCB pending.

---

## References

### Component Datasheets

- [Toshiba T6963CFG LCD Controller](https://www.ims-refacciones-industriales.com/datasheet/T6963CFG.pdf)
- [Lyontek LY62256 SRAM](https://www.lyontek.com.tw/pdf/lp/LY62256-3.0.pdf)
- [NJU7660A Voltage Converter](https://www.mouser.com/datasheet/2/294/NJU7660A_E-334573.pdf)
- [SS8550 PNP Transistor](https://www.hornby-electronic.com/data/watermark/main/20240802/ss8550-sot-23.pdf)
- [NXP KTY81 Temperature Sensor](https://www.nxp.com/docs/en/data-sheet/KTY81_SER.pdf)
- [Texas Instruments SN74HCT245](https://www.ti.com/product/SN74HCT245)

### Development Resources

- [PlatformIO](https://platformio.org/)
- [PlatformIO Documentation](https://docs.platformio.org/)
- [ESP32 Arduino Core](https://github.com/espressif/arduino-esp32)
- [Espressif GPIO Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html)
- [EasyEDA Pro](https://pro.easyeda.com/)

### Alternative Graphics Libraries

- [U8g2 Graphics Library](https://github.com/olikraus/u8g2)
- [U8g2 Display Constructors](https://github.com/olikraus/u8g2/wiki/u8g2setupcpp)

U8g2 was evaluated during the initial development planning.

The current diagnostic firmware uses direct controller access.

Component datasheets are used as technical references.

Exact component variants and circuit configurations remain
subject to verification.

---

## Disclaimer

This is an independent hardware reverse engineering and
development project.

The information provided in this repository is based on the
specific hardware sample under investigation.

Other PCB revisions, display variants and production batches
may differ electrically.

Incorrect wiring, excessive LCD bias voltage, insufficient
current limiting or incompatible logic levels may permanently
damage the display or microcontroller.

All experimental configurations should be independently
verified before use.

The current prototype has not been qualified for production
or unattended continuous operation.

This project is not affiliated with Nely Tech, Toshiba,
Espressif or any other component manufacturer.

---

**Project started:** 2026-12-26

**Last updated:** 2027-01-01

**Hardware revision:** V0.0.2

**Firmware build:** V0.0.7

**Project status:** Active development

**Current milestone:** Functional prototype consolidation

**Next milestone:** Reusable display driver and soldered prototype