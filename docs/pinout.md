# Connector Pinout and Interface Reconstruction

## 1. Overview

This document describes the reconstruction and electrical verification of the display module interface.

The original manufacturer-specific connector documentation was unavailable during the investigation.

The pin assignment was reconstructed using:

- PCB trace inspection
- Continuity measurements
- Resistance measurements
- Integrated circuit datasheets
- Supply voltage measurements
- Functional circuit analysis

All measurements apply to the following display module.

| Parameter | Value |
|---|---|
| Manufacturer | Nely Tech |
| Model | NT-G2401281A-FFSESW-NY |
| Controller | Toshiba T6963CFG |
| Resolution | 240 × 128 pixels |
| Interface | 8-bit parallel |
| Logic supply | 5 V |

## 2. Connector Overview

The PCB provides two connector positions.

| Connector | Positions | Populated contacts | Function |
|---|---:|---:|---|
| CN1 | 20 | 18 | Primary host interface |
| CN2 | 20 | 0 | Alternative connector footprint |

CN1 was used in the original installation.

Positions 19 and 20 were not populated.

CN2 provides an alternative connection footprint. Partial electrical continuity between CN1 and CN2 has been verified.

## 3. Connector Orientation

### 3.1 Front View

When looking at the front of the display with the connector located at the bottom:

- Pin 1 is located on the left.
- Pin 20 is located on the right.
- Pins 1–18 are populated.
- Pins 19 and 20 are unpopulated.

### 3.2 Rear View

When looking at the rear PCB with the connector located at the bottom:

- Pin 1 is located on the right.
- Pin 20 is located on the left.
- Pin numbering progresses from right to left.

> [!WARNING]
> The connector orientation is mirrored between the front and rear views. Always verify the PCB markings before connecting the power supply.

## 4. Complete CN1 Pin Assignment

| Pin | Signal | Direction | Description | Status |
|---:|---|---|---|---|
| 1 | FG | — | Frame ground | Confirmed |
| 2 | VSS | Supply | Logic ground | Confirmed |
| 3 | VDD | Supply | +5 V logic supply | Confirmed |
| 4 | V0 | Analog input | Probable contrast control | Partially verified |
| 5 | /WR | Input | Write enable | Confirmed |
| 6 | /RD | Input | Read enable | Confirmed |
| 7 | /CE | Input | Chip enable | Confirmed |
| 8 | C/D | Input | Command / Data selection | Confirmed |
| 9 | /RESET | Input | Hardware reset | Confirmed |
| 10 | D0 | Bidirectional | Data bit 0 | Confirmed |
| 11 | D1 | Bidirectional | Data bit 1 | Confirmed |
| 12 | D2 | Bidirectional | Data bit 2 | Confirmed |
| 13 | D3 | Bidirectional | Data bit 3 | Confirmed |
| 14 | D4 | Bidirectional | Data bit 4 | Confirmed |
| 15 | D5 | Bidirectional | Data bit 5 | Confirmed |
| 16 | D6 | Bidirectional | Data bit 6 | Confirmed |
| 17 | D7 | Bidirectional | Data bit 7 | Confirmed |
| 18 | FS1 | Input | Font selection | Confirmed |
| 19 | — | — | Unpopulated | Unused |
| 20 | — | — | Unpopulated | Unused |

Signal directions are specified from the display module's perspective.

Signals prefixed with `/` are active LOW.

## 5. Electrical Verification Method

### 5.1 Measurement Equipment

| Parameter | Value |
|---|---|
| Instrument | BENNING MM 3 |
| Measurement mode | Resistance |
| Primary measurement range | 200 Ω |
| Additional ranges | 20 kΩ / 200 kΩ |
| PCB operating state | Unpowered |
| Typical continuity readings | 0.1–0.3 Ω |

The initial continuity investigation was performed using a BENNING DUSPOL Digital.

Due to its relatively high continuity detection threshold and limited low-resistance resolution, the BENNING MM 3 was subsequently used for detailed PCB measurements.

### 5.2 Measurement Classification

| Observation | Interpretation |
|---|---|
| Stable resistance close to probe resistance | Probable direct electrical connection |
| Stable resistance in the kΩ range | Resistive circuit path |
| Increasing resistance | Possible capacitor charging |
| Overrange indication | Resistance exceeds the selected measurement range |
| Polarity-dependent resistance | Possible semiconductor junction |

An overrange indication alone does not establish complete electrical isolation.

## 6. Power Supply Identification

### 6.1 Logic Ground – CN1 Pin 2

The external SRAM was used as the primary reference for locating logic ground.

| Parameter | Value |
|---|---|
| Component | U11 |
| Part number | LY62256SL |
| Reference pin | 14 |
| Signal | VSS |
| Connector position | CN1 pin 2 |
| Measured resistance | 0.1 Ω |

The measured resistance confirms a direct connection between CN1 pin 2 and the SRAM ground terminal.

### 6.2 Logic Supply – CN1 Pin 3

| Parameter | Value |
|---|---|
| Component | U11 |
| Part number | LY62256SL |
| Reference pin | 28 |
| Signal | VCC |
| Connector position | CN1 pin 3 |
| Measured resistance | 0.1 Ω |
| Verified operating voltage | +5 V |

Additional continuity measurements confirmed connections to the positive supply terminals of U6, U7 and U9.

### 6.3 Frame Ground – CN1 Pin 1

| Measurement | Result |
|---|---:|
| CN1 pin 1 → Metal display frame | 0.1 Ω |
| CN1 pin 1 → CN1 pin 2 | >200 Ω |
| CN1 pin 2 → CN1 pin 3 | >200 Ω |

Frame ground and logic ground are not directly connected through a low-resistance path on the investigated PCB.

The original host system's grounding arrangement remains unknown.

Frame ground will initially remain disconnected during bench testing.

## 7. Contrast Control – CN1 Pin 4

CN1 pin 4 is associated with the transistor-based LCD bias control circuit.

### 7.1 Verified Connections

| Measurement | Result |
|---|---:|
| CN1 pin 4 → CN2 pin 4 | Continuity |
| CN1 pin 4 → J3 lower pad | Continuity |
| CN1 pin 4 → R7 right terminal | Approximately 0 Ω |
| CN1 pin 4 → R7 left terminal | 2.19 kΩ |
| R7 left terminal → Q1 base | Continuity |

### 7.2 Reconstructed Signal Path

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

### 7.3 Operating Measurements

| Configuration | Pin 4 voltage | R6 voltage |
|---|---:|---:|
| Floating input | +3.40 V | +4.85 V |
| 100 kΩ pull-down | +0.14 V | +0.73 V |

These measurements confirm that the external control input influences the internal LCD bias circuitry.

The required operating voltage and intended external control circuit remain under investigation.

> [!WARNING]
> Do not connect CN1 pin 4 directly to an ESP32 GPIO. The control circuitry is associated with an internally generated negative voltage supply.

See [Contrast Control](contrast-control.md) for additional information.

## 8. Digital Control Interface

The display uses an 8080-style parallel interface.

Control signals were identified by comparing the Toshiba T6963CFG pin assignment with physical PCB continuity measurements.

### 8.1 Control Signal Mapping

| CN1 Pin | Signal | U10 Pin | Verification |
|---:|---|---:|---|
| 5 | /WR | 18 | Confirmed |
| 6 | /RD | 19 | Confirmed |
| 7 | /CE | 20 | Confirmed |
| 8 | C/D | 21 | Confirmed |
| 9 | /RESET | 2 | Confirmed |

### 8.2 Control Signal Test Points

A group of four PCB vias is located below U10.

With the PCB rear side facing upwards and CN1 located at the bottom, the vias are numbered from left to right.

| Via | CN1 Pin | U10 Pin | Signal |
|---:|---:|---:|---|
| 1 | 5 | 18 | /WR |
| 2 | 6 | 19 | /RD |
| 3 | 7 | 20 | /CE |
| 4 | 8 | 21 | C/D |

The continuity measurements confirmed the reconstructed signal order.

### 8.3 Signal Functions

#### /WR – Write Enable

Active LOW write control signal.

Used by the host controller to transfer commands and data to the LCD controller.

#### /RD – Read Enable

Active LOW read control signal.

Allows the host controller to read status information and display memory.

The initial ESP32 implementation will use write-only communication.

#### /CE – Chip Enable

Active LOW device selection signal.

The LCD controller must be selected during host communication.

#### C/D – Command / Data

Selects the type of information transferred over the parallel bus.

| Logic level | Write operation | Read operation |
|---|---|---|
| LOW | Data write | Data read |
| HIGH | Command write | Status read |

#### /RESET – Hardware Reset

Active LOW reset input.

| CN1 Pin | U10 Pin | Measured resistance |
|---:|---:|---:|
| 9 | 2 | 0.2 Ω |

A hardware reset is required during controller initialization.

## 9. Parallel Data Bus

### 9.1 Data Line Assignment

The eight data lines were individually verified through continuity measurements.

| CN1 Pin | Signal | U10 Pin | Status |
|---:|---|---:|---|
| 10 | D0 | 10 | Confirmed |
| 11 | D1 | 11 | Confirmed |
| 12 | D2 | 12 | Confirmed |
| 13 | D3 | 13 | Confirmed |
| 14 | D4 | 14 | Confirmed |
| 15 | D5 | 15 | Confirmed |
| 16 | D6 | 16 | Confirmed |
| 17 | D7 | 17 | Confirmed |

### 9.2 Data Bus Test Points

A group of eight PCB vias is located below U10, adjacent to the four control signal vias.

With the rear PCB facing upwards and CN1 located at the bottom, the data vias progress from left to right.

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

The data bus is electrically bidirectional.

The initial firmware configuration will prevent read operations by holding /RD HIGH.

## 10. Font Selection – CN1 Pin 18

The Toshiba T6963CFG supports four different character width configurations through FS0 and FS1.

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

Since FS0 is permanently connected to logic ground, two configurations are available through CN1 pin 18.

| CN1 Pin 18 | Character size | Characters per line |
|---|---|---:|
| GND | 8 × 8 | 30 |
| VCC | 6 × 8 | 40 |

The initial firmware will use the 8 × 8 configuration.

## 11. Unused Connector Positions

### CN1 Pin 19

A resistive connection to the LED backlight anode was identified.

| Measurement | Result |
|---|---:|
| CN1 pin 19 → LED anode | 7.7 Ω |
| CN1 pin 19 → LED cathode | >200 Ω |

The measured resistance is consistent with the parallel combination of R17 and R18.

### CN1 Pin 20

| Measurement | Result |
|---|---:|
| CN1 pin 20 → LED cathode | >200 Ω |

The complete electrical function of pin 20 remains unverified.

Neither position was populated or externally connected in the original installation.

Both positions will remain unused during ESP32 integration.

## 12. Secondary Connector – CN2

CN2 is an unpopulated connector footprint located on the rear PCB.

The following connections have been verified.

| CN1 | CN2 | Result |
|---:|---:|---|
| Pin 2 | Pin 2 | Continuity |
| Pin 3 | Pin 3 | Continuity |
| Pin 4 | Pin 4 | Continuity |

The PCB layout suggests that CN2 may provide an alternative host interface.

Complete electrical equivalence between CN1 and CN2 has not yet been established.

## 13. Additional External Connections

### 13.1 LED Backlight

| Wire | PCB marking | Function |
|---|---|---|
| Red | A | LED anode |
| Black | K | LED cathode |

The backlight connection is independent of the originally populated CN1 interface.

An external current-limiting resistor is required for the investigated test configuration.

### 13.2 Temperature-Dependent Component

A separate red and black cable pair is routed into the display assembly.

| Parameter | Observation |
|---|---|
| Resistance | Approximately 1.92 kΩ |
| Temperature coefficient | Positive |
| Connection to backlight | No direct connection identified |
| Probable function | Temperature sensing |

This connection will remain unused during initial controller testing.

## 14. Proposed ESP32 Interface

### 14.1 Target Hardware

| Parameter | Configuration |
|---|---|
| Development board | ESP32 DevKit V1 |
| Header configuration | 30 pins |
| USB interface | USB-C |
| Logic voltage | 3.3 V |
| Display supply | External 5 V |
| Communication | 8-bit parallel |
| Operating mode | Write-only |
| Required GPIOs | 12 |

### 14.2 Proposed GPIO Assignment

| CN1 | Signal | ESP32 GPIO | Configuration |
|---:|---|---|---|
| 1 | FG | — | Initially disconnected |
| 2 | GND | GND | Common ground |
| 3 | VCC | — | External 5 V |
| 4 | V0 | — | External contrast circuit |
| 5 | /WR | GPIO 18 | Output |
| 6 | /RD | — | Fixed HIGH at display side |
| 7 | /CE | GPIO 19 | Output |
| 8 | C/D | GPIO 21 | Output |
| 9 | /RESET | GPIO 22 | Output |
| 10 | D0 | GPIO 13 | Output |
| 11 | D1 | GPIO 14 | Output |
| 12 | D2 | GPIO 25 | Output |
| 13 | D3 | GPIO 26 | Output |
| 14 | D4 | GPIO 27 | Output |
| 15 | D5 | GPIO 32 | Output |
| 16 | D6 | GPIO 33 | Output |
| 17 | D7 | GPIO 23 | Output |
| 18 | FS1 | — | GND |
| 19 | — | — | Unused |
| 20 | — | — | Unused |

The proposed GPIO assignment excludes the ESP32 boot strapping pins and the primary serial communication interface.

### 14.3 Logic-Level Conversion

The intended buffered interface consists of two 74HCT245 devices.

| Buffer | Function |
|---|---|
| IC1 | Eight parallel data lines |
| IC2 | Four control signals |

The proposed signal direction is from the ESP32 towards the display.

Unused buffer inputs must be connected to defined logic levels.

The final implementation must also account for power sequencing and defined control signal states during ESP32 startup.

### 14.4 Functional Interface Diagram

```mermaid
flowchart TD
    ESP["ESP32 DevKit V1"]
    DATA["74HCT245 Data Buffer"]
    CTRL["74HCT245 Control Buffer"]
    LCD["Nely NT-G2401281A"]
    PSU["External 5 V Supply"]
    USB["USB-C Power"]
    CONTRAST["Contrast Circuit"]

    USB --> ESP
    ESP -->|8 GPIOs| DATA
    ESP -->|4 GPIOs| CTRL
    DATA -->|D0–D7| LCD
    CTRL -->|WR, CE, CD, RESET| LCD
    PSU --> LCD
    PSU --> DATA
    PSU --> CTRL
    CONTRAST -->|CN1 Pin 4| LCD
```

The diagram represents the proposed signal architecture. Common ground and passive support components are omitted for clarity.

## 15. Pre-Power Checklist

Before connecting the ESP32 to the display:

- [ ] Verify CN1 orientation.
- [ ] Verify the external 5 V supply.
- [ ] Establish common logic ground.
- [ ] Remove temporary +5 V connections from /WR and /CE.
- [ ] Remove temporary ground connections from /RESET.
- [ ] Verify that /RD remains HIGH.
- [ ] Verify that FS1 is connected to GND.
- [ ] Verify all eight data lines.
- [ ] Verify the direction of the level converters.
- [ ] Verify defined startup states.
- [ ] Verify that no ESP32 GPIO is exposed to 5 V.
- [ ] Verify that CN1 pin 4 is isolated from ESP32 GPIOs.
- [ ] Verify backlight current limiting.
- [ ] Check for unintended supply rail connections.

## 16. Verification Status

| Investigation | Status |
|---|---|
| CN1 orientation | Confirmed |
| Frame ground | Confirmed |
| Logic ground | Confirmed |
| Logic supply | Confirmed |
| Digital control lines | Confirmed |
| Parallel data bus | Confirmed |
| Hardware reset | Confirmed |
| Font selection | Confirmed |
| Contrast signal path | Partially verified |
| CN2 equivalence | Partially verified |
| ESP32 GPIO assignment | Proposed |
| Level conversion | Pending |
| Controller communication | Pending |

## 17. References

- [Toshiba T6963CFG Datasheet](https://www.ims-refacciones-industriales.com/datasheet/T6963CFG.pdf)
- [Lyontek LY62256 Datasheet](https://www.lyontek.com.tw/pdf/lp/LY62256-3.0.pdf)
- [Texas Instruments SN74HCT245](https://www.ti.com/product/SN74HCT245)
- [Espressif ESP32 GPIO Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html)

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

Investigation status: Digital connector reconstruction completed.

Functional communication verification remains pending.