# Hardware Analysis

> **Bench update** — [Firmware 0.0.7 wiring and test results](bench-0.0.7.md) supersede earlier proposals and pending status entries below. CN1.20 supplies VEE. /RD uses D4. The prototype passed 16 RAM comparisons and rendered text and graphics.

## 1. Overview

This document describes the initial hardware investigation of the Nely NT-G2401281A-FFSESW-NY graphical LCD module.

The display was recovered without its original host controller, electrical schematics or complete manufacturer documentation.

The investigation aims to reconstruct the electrical architecture and establish the requirements for standalone operation using an ESP32 microcontroller.

## 2. Display Identification

| Parameter | Specification |
|---|---|
| Manufacturer | Nely Tech |
| Model | NT-G2401281A-FFSESW-NY |
| Date marking | 201407A |
| Display technology | Monochrome graphical LCD |
| Resolution | 240 × 128 pixels |
| Total pixels | 30,720 |
| Controller | Toshiba T6963CFG |
| Interface | 8-bit parallel |
| External SRAM | 32 KB |
| Logic supply | 5 V |
| Backlight | White LED |
| Main connector | CN1 |
| Secondary connector footprint | CN2 |

## 3. Investigation Methodology

The hardware investigation was performed using the following methods.

- Visual inspection of both PCB sides
- Identification of integrated circuits
- Component marking analysis
- PCB trace inspection
- Continuity measurements
- Resistance measurements
- Semiconductor junction testing
- DC voltage measurements
- Controlled electrical testing
- Comparison with available component datasheets

### Test Equipment

| Equipment | Purpose |
|---|---|
| BENNING MM 3 | Electrical measurements |
| BENNING DUSPOL Digital | Preliminary continuity testing |
| ELEGOO power supply module | Regulated power supply |
| Breadboard | Experimental circuits |
| External resistors | Current limiting and bias testing |
| 10 kΩ potentiometer | Experimental contrast adjustment |

## 4. PCB Architecture

The display module consists of several functional subsystems.

### 4.1 LCD Controller

The Toshiba T6963CFG provides the interface between the external host microcontroller and the LCD driver circuitry.

Its responsibilities include:

- Display memory management
- Character generation
- Graphics processing
- Display timing
- LCD driver synchronization
- Host communication

The controller is connected to an external SRAM device and a 6.00 MHz oscillator.

### 4.2 Display Memory

A Lyontek LY62256SL static RAM device provides 32 KB of external memory.

A monochrome framebuffer at the native display resolution requires:

240 × 128 / 8 = 3,840 bytes

The available SRAM capacity therefore exceeds the memory required for a single full-resolution framebuffer.

### 4.3 LCD Driver Circuitry

Five AVANT SDN8080G integrated circuits are installed on the PCB.

These devices form the LCD panel driver stage.

The exact individual segment and common driver assignments remain subject to further verification.

### 4.4 Negative Voltage Generation

Two JRC 7660 charge-pump voltage converters are installed at positions U6 and U7.

Continuity measurements indicate a cascaded configuration.

Physical voltage measurements confirmed the following operating points.

| Measurement point | Voltage |
|---|---:|
| Logic supply | +5.0 V |
| U6 output | Approximately −5.0 V |
| U7 output | −14.8 V |

The display module is capable of generating its own negative supply voltage.

Additional measurements are documented in
[Power Supply Analysis](power-supply.md).

### 4.5 LCD Bias and Contrast Circuitry

The LCD bias circuitry consists of:

- LM324 quad operational amplifier
- Resistor divider network
- PNP transistor control stage
- External control input
- Filtering capacitors

The total measured resistance of the main bias resistor network is 26.8 kΩ.

The external contrast control input is connected to CN1 pin 4 through a 2.2 kΩ resistor.

The detailed circuit investigation is documented in
[Contrast Control](contrast-control.md).

### 4.6 LED Backlight

The display incorporates an LED backlight with a separate electrical connection.

The backlight was successfully operated using a 5 V supply and an external series resistor.

Uneven illumination was observed during testing.

The cause remains under investigation.

See [Backlight Analysis](backlight.md).

### 4.7 Temperature-Dependent Component

A separate electrically isolated cable pair enters the display assembly beneath an encapsulated area.

The measured resistance increases with temperature.

The observed behavior is consistent with a positive temperature coefficient sensor.

The exact component type and its original function remain unconfirmed.

See [Temperature Sensor](temperature-sensor.md).

## 5. Connector Architecture

### CN1

CN1 is the primary host interface.

The PCB provides 20 connector positions, of which 18 were populated in the original installation.

The connector provides:

- Logic power supply
- Frame ground
- Contrast control
- Eight parallel data lines
- Host control signals
- Hardware reset
- Font selection

### CN2

CN2 is an unpopulated 20-position connector footprint.

Continuity measurements confirmed parallel connections between CN1 and CN2 for pins 2, 3 and 4.

The remaining CN2 connections have not yet been individually verified.

The complete CN1 interface is documented in
[Connector Pinout](pinout.md).

## 6. Unpopulated PCB Components

Several component footprints are unpopulated on the investigated PCB.

These include:

- U8
- Q2
- D1
- L1
- C10
- C11 to C14
- Several optional resistor positions
- Configuration solder jumpers

Their presence suggests that the PCB may support alternative hardware configurations or display variants.

The exact purpose of these optional circuits remains unverified.

## 7. Electrical Findings

| Investigation | Result |
|---|---|
| Logic supply | Verified |
| Controller identification | Verified |
| SRAM identification | Verified |
| Digital interface | Verified by continuity testing |
| Negative voltage generation | Verified |
| Bias resistor network | Verified |
| Contrast control response | Partially verified |
| Backlight operation | Verified |
| Temperature-dependent resistance | Verified |
| LCD rendering | Pending |
| Controller communication | Pending |

## 8. Outstanding Investigations

- Determine the nominal LCD bias voltage.
- Establish the intended external contrast control circuit.
- Verify the permissible backlight operating current.
- Investigate uneven backlight illumination.
- Identify the temperature sensor characteristics.
- Verify ESP32 logic-level compatibility.
- Establish communication with the LCD controller.
- Perform graphical rendering tests.
- Perform long-term stability testing.

## 9. Related Documentation

- [Component Identification](component-identification.md)
- [Connector Pinout](pinout.md)
- [Power Supply Analysis](power-supply.md)
- [Contrast Control](contrast-control.md)
- [Backlight Analysis](backlight.md)
- [Temperature Sensor](temperature-sensor.md)
- [ESP32 Integration](esp32-integration.md)
- [Test Results](test-results.md)

---

Investigation status: In progress

All electrical findings apply to the specific hardware sample under investigation.