# Connector Pinout and Interface Reconstruction

## 1. Overview

This document describes the reconstruction, electrical verification
and functional validation of the Nely Tech LCD module interface.

The original manufacturer-specific connector documentation was
unavailable during the initial investigation.

The pin assignment was reconstructed using:

- PCB trace inspection
- Continuity measurements
- Resistance measurements
- Integrated circuit datasheets
- Supply voltage measurements
- Functional circuit analysis
- ESP32 communication tests
- Display memory write/read verification
- Visual display validation

All measurements apply to the following display module.

| Parameter | Value |
|---|---|
| Manufacturer | Nely Tech |
| Model | NT-G2401281A-FFSESW-NY |
| Controller | Toshiba T6963CFG |
| Resolution | 240 × 128 pixels |
| Interface | 8-bit parallel |
| Logic supply | 5 V |
| Host controller | ESP32 DevKit V1 |
| Hardware revision | V0.0.2 |
| Firmware revision | V0.0.7 |
| Validation date | 2026-12-31 |
| Development stage | Functional breadboard prototype |

---

## 2. Connector Overview

The PCB provides two connector positions.

| Connector | Positions | Originally populated contacts | Function |
|---|---:|---:|---|
| CN1 | 20 | 18 | Primary host interface |
| CN2 | 20 | 0 | Alternative connector footprint |

CN1 was used in the original installation.

Positions 19 and 20 were originally unpopulated.

Further investigation identified electrical functions for both
positions.

| Position | Identified function | Prototype usage |
|---|---|---|
| CN1.19 | Alternative backlight input | Unconnected |
| CN1.20 | Negative voltage output (VEE) | Contrast adjustment |

CN2 provides an alternative connection footprint.

Partial electrical continuity between CN1 and CN2 has been verified.

---

## 3. Connector Orientation

### 3.1 Front View

When looking at the front of the display with the connector
located at the bottom:

- Pin 1 is located on the left.
- Pin 20 is located on the right.
- Pins 1–18 were originally populated.
- Pins 19 and 20 were originally unpopulated.

### 3.2 Rear View

When looking at the rear PCB with the connector located
at the bottom:

- Pin 1 is located on the right.
- Pin 20 is located on the left.
- Pin numbering progresses from right to left.

The EasyEDA schematic represents the rear view of the module.

> [!WARNING]
> The connector orientation is mirrored between the front and
> rear views. Always verify the PCB markings before connecting
> the power supply.

---

## 4. Complete CN1 Pin Assignment

| Pin | Signal | Direction | Description | Status |
|---:|---|---|---|---|
| 1 | FG | — | Frame ground | Confirmed |
| 2 | VSS | Supply | Logic ground | Confirmed |
| 3 | VDD | Supply | +5 V logic supply | Confirmed |
| 4 | V0 | Analog input | LCD contrast adjustment | Functionally verified |
| 5 | /WR | Input | Write enable | Verified |
| 6 | /RD | Input | Read enable | Verified |
| 7 | /CE | Input | Chip enable | Verified |
| 8 | C/D | Input | Command / Data selection | Verified |
| 9 | /RESET | Input | Hardware reset | Verified |
| 10 | D0 | Bidirectional | Data bit 0 | Verified |
| 11 | D1 | Bidirectional | Data bit 1 | Verified |
| 12 | D2 | Bidirectional | Data bit 2 | Verified |
| 13 | D3 | Bidirectional | Data bit 3 | Verified |
| 14 | D4 | Bidirectional | Data bit 4 | Verified |
| 15 | D5 | Bidirectional | Data bit 5 | Verified |
| 16 | D6 | Bidirectional | Data bit 6 | Verified |
| 17 | D7 | Bidirectional | Data bit 7 | Verified |
| 18 | FS1 | Input | Font selection | Confirmed |
| 19 | BL_IN | Supply input | Alternative backlight supply | Identified, unused |
| 20 | VEE | Analog output | Internally generated negative voltage | Functionally verified |

Signal directions are specified from the display module's perspective.

Signals prefixed with `/` are active LOW.

The signal names VEE and BL_IN describe the reconstructed
electrical functions of the corresponding connector positions.

> [!WARNING]
> CN1 pin 20 provides a negative voltage.
> It must not be connected directly to an ESP32 GPIO,
> the positive supply rail or ground.

---

## 5. Electrical Verification Method

### 5.1 Measurement Equipment

| Parameter | Value |
|---|---|
| Instrument | BENNING MM 3 |
| Measurement modes | Resistance / DC voltage |
| Primary resistance range | 200 Ω |
| Additional resistance ranges | 20 kΩ / 200 kΩ |
| Resistance measurement state | Unpowered |
| Voltage measurement state | Powered |
| Typical continuity readings | 0.1–0.3 Ω |
| Voltage reference | CN1 pin 2 (GND) |

The initial continuity investigation was performed using
a BENNING DUSPOL Digital.

Due to its relatively high continuity detection threshold
and limited low-resistance resolution, the BENNING MM 3
was subsequently used for detailed PCB measurements.

### 5.2 Measurement Classification

| Observation | Interpretation |
|---|---|
| Stable resistance close to probe resistance | Probable direct electrical connection |
| Stable resistance in the kΩ range | Resistive circuit path |
| Increasing resistance | Possible capacitor charging |
| Overrange indication | Resistance exceeds the selected measurement range |
| Polarity-dependent resistance | Possible semiconductor junction |

An overrange indication alone does not establish
complete electrical isolation.

### 5.3 Functional Verification

Electrical measurements were supplemented by functional tests
using an ESP32 DevKit V1.

The following operations were successfully demonstrated:

- Hardware reset
- Controller status register access
- Bidirectional parallel communication
- Display memory write operations
- Display memory read operations
- Data integrity verification
- Text rendering
- Graphics rendering
- Contrast adjustment
- Backlight operation

---

## 6. Power Supply Identification

### 6.1 Logic Ground – CN1 Pin 2

The external SRAM was used as the primary reference
for locating logic ground.

| Parameter | Value |
|---|---|
| Component | U11 |
| Part number | LY62256SL |
| Reference pin | 14 |
| Signal | VSS |
| Connector position | CN1 pin 2 |
| Measured resistance | 0.1 Ω |

The measured resistance confirms a direct connection
between CN1 pin 2 and the SRAM ground terminal.

### 6.2 Logic Supply – CN1 Pin 3

| Parameter | Value |
|---|---|
| Component | U11 |
| Part number | LY62256SL |
| Reference pin | 28 |
| Signal | VCC |
| Connector position | CN1 pin 3 |
| Measured resistance | 0.1 Ω |
| Nominal operating voltage | +5 V |

Additional continuity measurements confirmed connections
to the positive supply terminals of U6, U7 and U9.

### 6.3 Frame Ground – CN1 Pin 1

| Measurement | Result |
|---|---:|
| CN1 pin 1 → Metal display frame | 0.1 Ω |
| CN1 pin 1 → CN1 pin 2 | >200 Ω |
| CN1 pin 2 → CN1 pin 3 | >200 Ω |

Frame ground and logic ground are not directly connected
through a low-resistance path on the investigated PCB.

The original host system's grounding arrangement remains unknown.

Frame ground remains disconnected in hardware revision V0.0.2.

### 6.4 Prototype Power Supply

| Component | Power source |
|---|---|
| ESP32 DevKit V1 | USB-C |
| LCD logic supply | External +5 V |
| LCD backlight | External +5 V through R1 |
| RD pull-up | ESP32 3.3 V output |
| External 3.3 V rail | Unused |
| Ground | Common ground |

The LCD module and ESP32 share a common ground reference.

The ESP32 VIN pin remains disconnected.

---

## 7. Contrast Control – CN1 Pins 4 and 20

CN1 pin 4 is connected to the internal LCD bias control circuit.

Functional testing confirmed that the display requires
a negative contrast control voltage in the tested configuration.

CN1 pin 20 provides the internally generated negative
voltage used by the external contrast adjustment circuit.

### 7.1 Verified Connections

The following measurements refer to components located
on the original LCD PCB.

| Measurement | Result |
|---|---:|
| CN1 pin 4 → CN2 pin 4 | Continuity |
| CN1 pin 4 → J3 lower pad | Continuity |
| CN1 pin 4 → R7 right terminal | Approximately 0 Ω |
| CN1 pin 4 → R7 left terminal | 2.19 kΩ |
| R7 left terminal → Q1 base | Continuity |

### 7.2 Reconstructed Internal Signal Path

```mermaid
flowchart TD
    A["CN1 Pin 4"] --- B["CN2 Pin 4"]
    A --- C["J3 lower pad"]
    A --- D["R7 2.2 kΩ"]
    D --- E["Q1 Base"]
    F["U7 negative output"] --- G["Q1 Collector"]
    H["Q1 Emitter"] --- I["R6"]
    I --- J["LM324 negative supply"]
    I --- K["LCD bias resistor network"]
```

The component designators in this diagram refer to
the original LCD assembly.

The diagram represents the reconstructed internal circuit
and is not an official manufacturer schematic.

### 7.3 Initial Operating Measurements

| Configuration | Pin 4 voltage | Internal R6 voltage |
|---|---:|---:|
| Floating input | +3.40 V | +4.85 V |
| 100 kΩ pull-down | +0.14 V | +0.73 V |

These measurements confirmed that the external control
input influences the internal LCD bias circuitry.

However, pulling the contrast input towards ground
did not produce a readable display.

### 7.4 Negative Voltage Output – CN1 Pin 20

Further investigation identified a negative voltage output
at CN1 pin 20.

| Measurement | Result |
|---|---:|
| VEE unloaded | Approximately −14.2 V |
| VEE during one loaded test | −13.67 V |
| Reference | CN1 pin 2 |

This output is used as the negative supply for the
external contrast adjustment circuit.

### 7.5 Validated External Contrast Circuit

The following component designators refer to the external
prototype schematic V0.0.2.

| Component | Value | Function |
|---|---|---|
| PR1 | 100 kΩ (W104) | Contrast adjustment |
| R2 | 10 kΩ | Series resistance |

| Connection | Destination |
|---|---|
| PR1 upper terminal | GND |
| PR1 wiper | CN1 pin 4 (V0) |
| PR1 lower terminal | R2 |
| R2 remaining terminal | CN1 pin 20 (VEE) |

```mermaid
flowchart TD
    GND["GND"] --- PR1["PR1 100 kΩ"]
    PR1 --- R2["R2 10 kΩ"]
    R2 --- VEE["CN1.20 VEE"]
    PR1 -->|Wiper| V0["CN1.4 V0"]
```

### 7.6 Functional Contrast Measurements

| V0 voltage | Visual observation |
|---:|---|
| Approximately 0 V | No visible image |
| Approximately −9.7 V | No visible image |
| Approximately −11.1 V | Faint image |
| Approximately −12.4 V | Clearly readable image |

The prototype achieved a clearly readable display
at approximately −12.4 V relative to logic ground.

This value represents an experimentally determined
operating point for the investigated module.

It is not a guaranteed manufacturer specification.

> [!WARNING]
> Do not connect CN1 pins 4 or 20 directly to ESP32 GPIOs.
> Both connections are associated with negative voltages.
> Verify the permitted LCD bias voltage before changing
> the adjustment range or supply voltage.

See [Contrast Control](contrast-control.md) for additional information.

---

## 8. Digital Control Interface

The display uses an 8080-style parallel interface.

Control signals were identified by comparing the Toshiba
T6963CFG pin assignment with physical PCB continuity measurements.

### 8.1 Control Signal Mapping

| CN1 Pin | Signal | U10 Pin | ESP32 | Verification |
|---:|---|---:|---|---|
| 5 | /WR | 18 | D18 | Verified |
| 6 | /RD | 19 | D4 | Verified |
| 7 | /CE | 20 | D19 | Verified |
| 8 | C/D | 21 | D21 | Verified |
| 9 | /RESET | 2 | D22 via Q1 | Verified |

### 8.2 Control Signal Test Points

A group of four PCB vias is located below U10.

With the PCB rear side facing upwards and CN1 located
at the bottom, the vias are numbered from left to right.

| Via | CN1 Pin | U10 Pin | Signal |
|---:|---:|---:|---|
| 1 | 5 | 18 | /WR |
| 2 | 6 | 19 | /RD |
| 3 | 7 | 20 | /CE |
| 4 | 8 | 21 | C/D |

The continuity measurements confirmed the reconstructed
signal order.

### 8.3 Signal Functions

#### /WR – Write Enable

Active LOW write control signal.

Used by the host controller to transfer commands
and data to the LCD controller.

Connected to ESP32 D18 through R23 (1 kΩ).

#### /RD – Read Enable

Active LOW read control signal.

Allows the host controller to read status information
and display memory.

| Component | Value | Connection |
|---|---|---|
| R5 | 1 kΩ | ESP32 D4 to CN1.6 |
| R6 | 10 kΩ | CN1.6 to ESP32 3.3 V |

The pull-up resistor is located on the LCD side of R5.

| Test condition | Measured /RD voltage |
|---|---:|
| Idle | 3.25 V |
| Read active | 0.30 V |
| Return to idle | 3.25 V |

The original write-only configuration has been replaced
by bidirectional communication.

#### /CE – Chip Enable

Active LOW device selection signal.

The LCD controller must be selected during host communication.

Connected to ESP32 D19 through R24 (1 kΩ).

#### C/D – Command / Data

Selects the type of information transferred over the parallel bus.

| Logic level | Write operation | Read operation |
|---|---|---|
| LOW | Data write | Data read |
| HIGH | Command write | Status read |

Connected to ESP32 D21 through R25 (1 kΩ).

#### /RESET – Hardware Reset

Active LOW reset input.

| CN1 Pin | U10 Pin | Measured resistance |
|---:|---:|---:|
| 9 | 2 | 0.2 Ω |

The hardware reset input is controlled through
an external NPN transistor.

### 8.4 Hardware Reset Circuit

| Component | Value | Function |
|---|---|---|
| Q1 | 2N2222A | NPN switching transistor |
| R3 | 1 kΩ | Base current limiting |
| R4 | 100 kΩ | Base pull-down |

| Transistor terminal | Connection |
|---|---|
| Collector | CN1 pin 9 |
| Base | ESP32 D22 through R3 |
| Emitter | GND |

R4 connects the transistor base to ground.

The transistor inverts the reset control signal.

| ESP32 D22 | LCD /RESET | Function |
|---|---|---|
| LOW | HIGH | Normal operation |
| HIGH | LOW | Hardware reset |

Measured reset voltages:

| State | Voltage |
|---|---:|
| Reset active | 0.04 V |
| Reset inactive | 4.88 V |

The reset circuit was successfully verified during
controller initialization.

### 8.5 Control Signal Series Resistors

| Signal | ESP32 | Resistor | Value |
|---|---|---|---:|
| /WR | D18 | R23 | 1 kΩ |
| /CE | D19 | R24 | 1 kΩ |
| C/D | D21 | R25 | 1 kΩ |

The breadboard implementation uses two parallel
2 kΩ resistors per signal.

The schematic represents their equivalent resistance
of 1 kΩ per signal.

These resistors provide series resistance.
They do not perform active logic-level translation.

---

## 9. Parallel Data Bus

### 9.1 Data Line Assignment

The eight data lines were individually verified through
continuity measurements and functional communication tests.

| CN1 Pin | Signal | U10 Pin | ESP32 | Status |
|---:|---|---:|---|---|
| 10 | D0 | 10 | D13 | Verified |
| 11 | D1 | 11 | D14 | Verified |
| 12 | D2 | 12 | D25 | Verified |
| 13 | D3 | 13 | D26 | Verified |
| 14 | D4 | 14 | D27 | Verified |
| 15 | D5 | 15 | D32 | Verified |
| 16 | D6 | 16 | D33 | Verified |
| 17 | D7 | 17 | D23 | Verified |

D0 represents the least significant bit.

D7 represents the most significant bit.

### 9.2 Data Bus Test Points

A group of eight PCB vias is located below U10,
adjacent to the four control signal vias.

With the rear PCB facing upwards and CN1 located
at the bottom, the data vias progress from left to right.

| Via | Data signal | CN1 Pin |
|---:|---|---:|
| 1 | D0 | 10 |
| 2 | D1 | 11 |
| 3 | D2 | 12 |
| 4 | D3 | 13 |
| 5 | D4 | 14 |
| 6 | D5 | 15 |
| 7 | D6 | 16 |
| 8 | D7 | 17 |

### 9.3 Bidirectional Operation

The data bus supports both read and write operations.

| Operation | ESP32 data pin direction |
|---|---|
| Command write | Output |
| Data write | Output |
| Status read | Input |
| Display memory read | Input |

The firmware must release the ESP32 data bus before
enabling LCD read operations.

Simultaneous driving of the bus by both devices
must be prevented.

### 9.4 Passive Voltage Adaptation

Each data line uses a resistive network consisting of:

- One 5 kΩ series resistor
- One 10 kΩ pull-down resistor on the ESP32 side

The following designators correspond to hardware V0.0.2.

| LCD signal | ESP32 | Series 5 kΩ | Pull-down 10 kΩ |
|---|---|---|---|
| D0 | D13 | R7 | R8 |
| D1 | D14 | R9 | R10 |
| D2 | D25 | R11 | R12 |
| D3 | D26 | R14 | R13 |
| D4 | D27 | R16 | R15 |
| D5 | D32 | R18 | R17 |
| D6 | D33 | R20 | R19 |
| D7 | D23 | R22 | R21 |

During LCD read operations, the nominal divider voltage
can be calculated using:

```text
Vout = Vin × Rpull-down / (Rseries + Rpull-down)

Vout = 5 V × 10 kΩ / (5 kΩ + 10 kΩ)

Vout ≈ 3.33 V
```

The actual voltage depends on the LCD output voltage,
resistor tolerances and circuit loading.

### 9.5 Measured Read Voltage

The following HIGH levels were measured during
a static controller status read.

| ESP32 pin | Measured voltage |
|---|---:|
| D13 | 3.04 V |
| D14 | 3.04 V |
| D32 | 3.04 V |

The measured levels were successfully interpreted
by the ESP32 during prototype testing.

> [!IMPORTANT]
> The passive resistor interface has been functionally
> validated on the breadboard prototype.
>
> Electrical margins, resistor tolerances, signal timing
> and power sequencing require further evaluation before
> designing a production PCB.

### 9.6 Display Memory Verification

The following test patterns were written to the controller's
external display memory and subsequently read back.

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

| Parameter | Result |
|---|---|
| Test patterns | 16 |
| Successful comparisons | 16 |
| Failed comparisons | 0 |
| Final controller status | 0x2B |
| Result | PASS |

This test confirms successful bidirectional communication
for all eight data bits at the tested memory locations.

It does not constitute a complete SRAM integrity test.

---

## 10. Font Selection – CN1 Pin 18

The Toshiba T6963CFG supports four different character
width configurations through FS0 and FS1.

### 10.1 Verified Connections

| Controller signal | U10 Pin | Connection |
|---|---:|---|
| FS0 | 8 | Logic ground |
| FS1 | 9 | CN1 pin 18 |

### 10.2 Controller Font Configuration

| FS0 | FS1 | Character size |
|---|---|---|
| HIGH | HIGH | 5 × 8 |
| LOW | HIGH | 6 × 8 |
| HIGH | LOW | 7 × 8 |
| LOW | LOW | 8 × 8 |

Since FS0 is permanently connected to logic ground,
two configurations are available through CN1 pin 18.

| CN1 Pin 18 | Character size | Characters per line |
|---|---|---:|
| GND | 8 × 8 | 30 |
| HIGH | 6 × 8 | 40 |

### 10.3 Current Prototype Configuration

| Parameter | Value |
|---|---|
| FS0 | LOW |
| FS1 | LOW |
| Character size | 8 × 8 |
| Text columns | 30 |
| Text rows | 16 |
| Graphics bytes per row | 30 |
| Graphics rows | 128 |
| Graphics memory requirement | 3840 bytes |

CN1 pin 18 is permanently connected to ground
in hardware revision V0.0.2.

Changing the software column configuration alone
does not change the hardware font selection.

---

## 11. Additional Connector Positions

### 11.1 CN1 Pin 19 – BL_IN

A resistive connection to the LED backlight anode
was identified.

| Measurement | Result |
|---|---:|
| CN1 pin 19 → LED anode | 7.7 Ω |
| CN1 pin 19 → LED cathode | >200 Ω |

The measured resistance is consistent with the parallel
combination of R17 and R18 on the original LCD PCB.

Both internal resistors are rated at 15 Ω nominal.

```text
15 Ω || 15 Ω = 7.5 Ω
```

CN1 pin 19 provides an alternative electrical connection
to the backlight circuit.

**CN1 pin 19 remains unconnected in hardware V0.0.2.**

The prototype uses the separate factory-installed
backlight cables.

### 11.2 CN1 Pin 20 – VEE

| Measurement | Result |
|---|---:|
| CN1 pin 20 → LED cathode | >200 Ω |
| Unloaded output voltage | Approximately −14.2 V |

CN1 pin 20 provides an internally generated negative voltage.

The output is used by the external contrast adjustment circuit.

Its function was verified through successful display
contrast adjustment and visual rendering tests.

The maximum permissible output current has not been established.

---

## 12. Secondary Connector – CN2

CN2 is an unpopulated connector footprint located
on the rear PCB.

The following connections have been verified.

| CN1 | CN2 | Result |
|---|---|---|
| Pin 2 | Pin 2 | Continuity |
| Pin 3 | Pin 3 | Continuity |
| Pin 4 | Pin 4 | Continuity |

The PCB layout suggests that CN2 may provide
an alternative host interface.

Complete electrical equivalence between CN1 and CN2
has not yet been established.

CN2 remains unused in the current prototype.

---

## 13. Additional External Connections

### 13.1 LED Backlight

| Wire | PCB marking | Schematic pin | Function |
|---|---|---:|---|
| Red | A | 21 | LED anode |
| Black | K | 22 | LED cathode |

The backlight connection is independent of the originally
populated CN1 interface.

The current prototype uses the following configuration.

| Parameter | Value |
|---|---|
| Supply voltage | +5 V nominal |
| External series resistor | R1 |
| Resistance | 10 Ω |
| LED anode | +5 V through R1 |
| LED cathode | GND |
| CN1 pin 19 | Unconnected |
| Brightness control | Fixed |

Pins 21 and 22 are schematic identifiers for the separate
backlight wires.

They are not physical positions on CN1.

Backlight current and resistor power dissipation must be
evaluated before final PCB implementation.

See [Backlight Analysis](backlight.md).

### 13.2 Temperature-Dependent Component

A separate red and black cable pair is routed into
the display assembly.

| Parameter | Observation |
|---|---|
| Resistance | Approximately 1.92 kΩ |
| Temperature coefficient | Positive |
| Connection to backlight | No direct connection identified |
| Probable function | Temperature sensing |

| Schematic pin | Signal | Wire |
|---:|---|---|
| 23 | TEMP_R | Red |
| 24 | TEMP_B | Black |

Pins 23 and 24 represent separate external wires.

Both remain disconnected in hardware V0.0.2.

The exact component type and temperature characteristic
remain under investigation.

See [Temperature Sensor](temperature-sensor.md).

---

## 14. Implemented ESP32 Interface

### 14.1 Target Hardware

| Parameter | Configuration |
|---|---|
| Development board | ESP32 DevKit V1 |
| Processor | ESP32-D0WD-V3 |
| Silicon revision | 3.1 |
| Header configuration | 30 pins |
| USB interface | USB-C |
| USB-to-UART bridge | CP2102 |
| Flash memory | 4 MB |
| Logic voltage | 3.3 V |
| Display supply | External 5 V |
| Communication | 8-bit parallel |
| Operating mode | Bidirectional |
| Data GPIOs | 8 |
| Control GPIOs | 5 |
| Total GPIOs | 13 |

### 14.2 Verified GPIO Assignment

| CN1 | Signal | ESP32 board pin | GPIO | Configuration |
|---:|---|---|---:|---|
| 1 | FG | — | — | Unconnected |
| 2 | VSS | GND | — | Common ground |
| 3 | VDD | — | — | External +5 V |
| 4 | V0 | — | — | PR1 wiper |
| 5 | /WR | D18 | 18 | Output |
| 6 | /RD | D4 | 4 | Output |
| 7 | /CE | D19 | 19 | Output |
| 8 | C/D | D21 | 21 | Output |
| 9 | /RESET | D22 | 22 | Inverted through Q1 |
| 10 | D0 | D13 | 13 | Bidirectional |
| 11 | D1 | D14 | 14 | Bidirectional |
| 12 | D2 | D25 | 25 | Bidirectional |
| 13 | D3 | D26 | 26 | Bidirectional |
| 14 | D4 | D27 | 27 | Bidirectional |
| 15 | D5 | D32 | 32 | Bidirectional |
| 16 | D6 | D33 | 33 | Bidirectional |
| 17 | D7 | D23 | 23 | Bidirectional |
| 18 | FS1 | GND | — | Fixed LOW |
| 19 | BL_IN | — | — | Unconnected |
| 20 | VEE | — | — | Negative contrast supply |

The primary serial communication interface remains available
for programming and diagnostic output.

### 14.3 Implemented Interface Components

| Designator | Value | Function |
|---|---|---|
| R1 | 10 Ω | Backlight series resistor |
| R2 | 10 kΩ | Contrast network |
| R3 | 1 kΩ | Reset transistor base resistor |
| R4 | 100 kΩ | Reset transistor base pull-down |
| R5 | 1 kΩ | Read control series resistor |
| R6 | 10 kΩ | Read control pull-up |
| R7–R22 | 5 kΩ / 10 kΩ | Data bus resistor networks |
| R23 | 1 kΩ | Write control series resistor |
| R24 | 1 kΩ | Chip enable series resistor |
| R25 | 1 kΩ | Command/data series resistor |
| PR1 | 100 kΩ | Contrast adjustment |
| Q1 | 2N2222A | Hardware reset transistor |

The originally proposed 74HCT245 buffer implementation
was not used in the breadboard prototype.

The implemented interface uses passive resistor networks
and a discrete reset transistor.

### 14.4 Functional Interface Diagram

```mermaid
flowchart TD
    USB["USB-C Power"] --> ESP["ESP32 DevKit V1"]
    PSU["External 5 V Supply"] --> LCD["Nely LCD 240 × 128"]

    ESP <-->|8 data lines| DATA["R7–R22 Data Network"]
    DATA <-->|D0–D7| LCD

    ESP --> CTRL["R23–R25"]
    CTRL -->|WR, CE, C/D| LCD

    ESP --> RD["R5 and R6"]
    RD -->|RD| LCD

    ESP --> RESET["Q1, R3 and R4"]
    RESET -->|RESET| LCD

    LCD -->|VEE| CONTRAST["PR1 and R2"]
    CONTRAST -->|V0| LCD

    PSU --> R1["R1 10 Ω"]
    R1 --> BL["LED Backlight"]
```

Common ground connections and individual passive
component connections are omitted for clarity.

### 14.5 Hardware Schematic

- [Hardware Test Setup V0.0.2 – PDF](../hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.pdf)
- [Hardware Test Setup V0.0.2 – PNG](../hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.png)

### 14.6 Firmware References

- [GPIO Definitions](../firmware/Nely_ESP32/include/pins.h)
- [Diagnostic Firmware](../firmware/Nely_ESP32/src/main.cpp)
- [PlatformIO Configuration](../firmware/Nely_ESP32/platformio.ini)

---

## 15. Pre-Power Checklist

Before connecting or powering the ESP32 and display:

- [ ] Verify CN1 orientation.
- [ ] Verify the external 5 V supply.
- [ ] Establish common logic ground.
- [ ] Verify that ESP32 VIN is disconnected.
- [ ] Verify that CN1 pin 19 is disconnected.
- [ ] Verify the negative voltage connection at CN1 pin 20.
- [ ] Verify the contrast adjustment network.
- [ ] Verify the reset transistor pin assignment.
- [ ] Verify the reset base pull-down resistor.
- [ ] Verify the /RD pull-up to ESP32 3.3 V.
- [ ] Verify that /RD is not permanently connected to +5 V.
- [ ] Verify all eight data resistor networks.
- [ ] Verify the position of all data pull-down resistors.
- [ ] Verify the control signal series resistors.
- [ ] Verify that FS1 is connected to GND.
- [ ] Verify that no ESP32 GPIO is directly exposed to 5 V.
- [ ] Verify that negative voltages cannot reach ESP32 GPIOs.
- [ ] Verify backlight current limiting.
- [ ] Check for unintended supply rail connections.
- [ ] Verify defined bus states during startup.
- [ ] Verify safe power sequencing.

---

## 16. Verification Status

### 16.1 Electrical and Functional Verification

| Investigation | Status |
|---|---|
| CN1 orientation | Confirmed |
| Frame ground | Confirmed |
| Logic ground | Confirmed |
| Logic supply | Confirmed |
| Digital control lines | Verified |
| Parallel data bus | Verified |
| Hardware reset | PASS |
| Negative voltage output | Verified |
| Contrast adjustment | PASS |
| ESP32 GPIO assignment | Verified |
| Controller status read | PASS |
| Display memory write/read | PASS |
| Text rendering | PASS |
| Graphics rendering | PASS |
| Backlight operation | PASS |
| CN2 equivalence | Partially verified |
| Temperature sensor | Pending |
| Long-term stability | Pending |
| Production PCB qualification | Pending |

### 16.2 Controller Communication Results

| Parameter | Result |
|---|---|
| Status scan samples | 20 |
| Ready status | 20 / 20 |
| Invalid status samples | 0 |
| Observed status values | 0x23 / 0xA3 |
| RAM test patterns | 16 |
| RAM test passed | 16 / 16 |
| RAM test failed | 0 |
| Final RAM test status | 0x2B |

### 16.3 Remaining Engineering Tasks

- Evaluate logic-level compatibility across supply tolerances.
- Evaluate bidirectional bus timing.
- Evaluate resistor network tolerances.
- Verify safe power sequencing.
- Evaluate backlight current and thermal performance.
- Characterize the negative voltage output.
- Establish permissible LCD contrast voltage limits.
- Identify the temperature-dependent component.
- Perform extended stability testing.
- Develop a dedicated PCB interface.

---

## 17. References

- [Toshiba T6963CFG Datasheet](https://www.ims-refacciones-industriales.com/datasheet/T6963CFG.pdf)
- [Lyontek LY62256 Datasheet](https://www.lyontek.com.tw/pdf/lp/LY62256-3.0.pdf)
- [Espressif ESP32 GPIO Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html)
- [Texas Instruments SN74HCT245 – Previously considered buffer](https://www.ti.com/product/SN74HCT245)

---

## 18. Related Documentation

- [Hardware Analysis](hardware-analysis.md)
- [Component Identification](component-identification.md)
- [Power Supply Analysis](power-supply.md)
- [Contrast Control](contrast-control.md)
- [Backlight Analysis](backlight.md)
- [Temperature Sensor](temperature-sensor.md)
- [ESP32 Integration](esp32-integration.md)
- [Test Results](test-results.md)

---

**Investigation status:** Functional breadboard prototype validated.

**Hardware revision:** V0.0.2

**Firmware revision:** V0.0.7

**Last updated:** 2026-12-31