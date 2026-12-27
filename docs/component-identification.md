# Component Identification

## 1. Overview

This document provides an inventory of the electronic components identified on the Nely NT-G2401281A-FFSESW-NY display module.

Component identification is based on package markings, PCB reference designators, electrical measurements and available manufacturer datasheets.

The exact component variant is documented wherever sufficient evidence is available.

## 2. Integrated Circuit Inventory

| Reference | Component | Manufacturer | Function |
|---|---|---|---|
| U1 | SDN8080G | AVANT | LCD driver |
| U2 | SDN8080G | AVANT | LCD driver |
| U3 | SDN8080G | AVANT | LCD driver |
| U4 | SDN8080G | AVANT | LCD driver |
| U5 | SDN8080G | AVANT | LCD driver |
| U6 | 7660 | JRC | Voltage inverter |
| U7 | 7660 | JRC | Voltage inverter |
| U8 | Unpopulated | — | Optional circuitry |
| U9 | LM324 | ARTSCHIP | Quad operational amplifier |
| U10 | T6963CFG | Toshiba | LCD controller |
| U11 | LY62256SL-70LL | Lyontek | Static RAM |
| Q1 | Y2 marking | Unconfirmed | PNP transistor |
| Q2 | Unpopulated | — | Optional circuitry |
| X1 | 6.00M | Unconfirmed | Frequency reference |

## 3. U10 – Toshiba T6963CFG

### Identification

| Parameter | Value |
|---|---|
| Manufacturer | Toshiba |
| Part number | T6963CFG |
| Component type | Dot-matrix LCD controller |
| Host interface | 8-bit parallel |
| Operating voltage | 4.5–5.5 V |
| Maximum external memory | 64 KB |
| Integrated character generator | Yes |
| External graphics memory | Supported |
| Maximum specified oscillator frequency | 5.5 MHz |

### Functional Description

The T6963CFG provides the main communication interface between the external host and the LCD module.

The controller manages:

- External display memory
- Text and graphics areas
- Character generation
- Display timing
- Cursor control
- LCD driver synchronization
- Parallel host communication

### Relevant Pin Assignment

| Pin | Signal | PCB connection |
|---:|---|---|
| 1 | /HALT | Further verification required |
| 2 | /RESET | CN1 pin 9 |
| 8 | FS0 | GND |
| 9 | FS1 | CN1 pin 18 |
| 10 | D0 | CN1 pin 10 |
| 11 | D1 | CN1 pin 11 |
| 12 | D2 | CN1 pin 12 |
| 13 | D3 | CN1 pin 13 |
| 14 | D4 | CN1 pin 14 |
| 15 | D5 | CN1 pin 15 |
| 16 | D6 | CN1 pin 16 |
| 17 | D7 | CN1 pin 17 |
| 18 | /WR | CN1 pin 5 |
| 19 | /RD | CN1 pin 6 |
| 20 | /CE | CN1 pin 7 |
| 21 | C/D | CN1 pin 8 |

### Electrical Characteristics

| Parameter | Value |
|---|---:|
| Minimum supply voltage | 4.5 V |
| Typical supply voltage | 5.0 V |
| Maximum operating supply voltage | 5.5 V |
| Minimum HIGH input voltage | VDD − 2.2 V |
| Maximum LOW input voltage | 0.8 V |
| Minimum HIGH input at 5 V | 2.8 V |

Direct 3.3 V operation requires evaluation of the available logic-level margins, power sequencing and possible backfeeding.

### Reference

[Toshiba T6963CFG Datasheet](https://www.ims-refacciones-industriales.com/datasheet/T6963CFG.pdf)

## 4. U11 – Lyontek LY62256SL-70LL

### Identification

| Parameter | Value |
|---|---|
| Manufacturer | Lyontek |
| Part number | LY62256SL-70LL |
| Memory type | Asynchronous SRAM |
| Organization | 32,768 × 8 bits |
| Total capacity | 32 KB |
| Access time | 70 ns |
| Package | 28-pin SOP |

### Functional Description

The SRAM provides external memory for the Toshiba LCD controller.

The native monochrome framebuffer requires 3,840 bytes.

The remaining memory can potentially be used for additional graphics pages, character storage and text areas, depending on the controller configuration.

### Verified Connections

| SRAM pin | Signal | Connection | Resistance |
|---:|---|---|---:|
| 14 | VSS | CN1 pin 2 | 0.1 Ω |
| 28 | VCC | CN1 pin 3 | 0.1 Ω |

These measurements provided the initial reference points for identifying the display power supply connections.

### Reference

[Lyontek LY62256 Datasheet](https://www.lyontek.com.tw/pdf/lp/LY62256-3.0.pdf)

## 5. U1–U5 – AVANT SDN8080G

### Identification

| Parameter | Value |
|---|---|
| Manufacturer | AVANT Electronics |
| Part number | SDN8080G |
| Quantity | 5 |
| Component type | Common/segment LCD driver |
| Output channels | 80 |
| Logic supply range | 2.7–5.5 V |
| LCD bias voltage range | 6–28 V |
| Supported duty cycle | 1/64–1/256 |
| External bias levels | 4 |

### Functional Description

The SDN8080G is designed for large dot-matrix STN LCD applications.

Each device can operate as either a common driver or a segment driver, depending on its hardware configuration.

### Probable Driver Distribution

The native display resolution requires 240 segment outputs and 128 common outputs.

A possible configuration is:

| Function | Quantity | Available outputs |
|---|---:|---:|
| Segment drivers | 3 | 240 |
| Common drivers | 2 | 160 |
| Total | 5 | 400 |

This distribution is consistent with the number of installed driver ICs.

The individual driver assignments have not yet been verified through mode-selection pin measurements.

### LCD Bias Considerations

The manufacturer's specified LCD bias voltage range is 6–28 V.

The previously measured resistor network voltage difference of 4.27 V is below this range.

Further investigation is required to establish:

- Actual driver supply voltages
- Required panel operating voltage
- Correct LCD bias configuration
- Intended contrast adjustment range

The driver IC operating limits must not be interpreted as the rated operating voltage of the LCD panel.

### Reference

[AVANT SDN8080G Datasheet](https://www.displayfuture.com/Display/datasheet/controller/SDN8080G.pdf)

## 6. U6 and U7 – JRC 7660

### Identification

| Parameter | Value |
|---|---|
| Package marking | 7660 |
| Manufacturer marking | JRC |
| Quantity | 2 |
| Component type | Switched-capacitor voltage converter |
| Package | 8-pin SMD |

The NJU7660 family is used as a technical reference.

The exact installed component revision remains unconfirmed.

### Relevant Pin Functions

| Pin | Function |
|---:|---|
| 2 | CAP+ |
| 3 | GND / Reference |
| 4 | CAP− |
| 5 | Voltage output |
| 6 | Low-voltage configuration |
| 7 | Oscillator |
| 8 | Positive supply |

### Verified Circuit Connections

| Connection | Status |
|---|---|
| U6 pin 8 → CN1 pin 3 | Confirmed |
| U7 pin 8 → CN1 pin 3 | Confirmed |
| U6 pin 3 → CN1 pin 2 | Confirmed |
| U7 pin 3 → U6 pin 5 | Confirmed |
| U7 pin 5 → Q1 single terminal | Confirmed |

### Measured Operating Voltages

| Measurement point | Voltage relative to logic ground |
|---|---:|
| U6 pin 8 | +5 V |
| U6 pin 5 | Approximately −5 V |
| U7 pin 8 | +5 V |
| U7 pin 3 | Approximately −5 V |
| U7 pin 5 | −14.8 V |

The measured configuration is consistent with cascaded negative voltage generation.

The second converter operates with an effective supply difference of approximately 10 V between its positive supply and local reference.

### Reference

[Nisshinbo NJU7660A Product Information](https://www.nisshinbo-microdevices.co.jp/en/products/charge-pump/spec/?product=nju7660a)

## 7. U9 – LM324

### Identification

| Parameter | Value |
|---|---|
| Manufacturer marking | ARTSCHIP |
| Part number | LM324 |
| Component type | Quad operational amplifier |
| Amplifier channels | 4 |
| Package | 14-pin SMD |

### Pin Assignment

| Pin | Function |
|---:|---|
| 1 | Amplifier 1 output |
| 2 | Amplifier 1 inverting input |
| 3 | Amplifier 1 non-inverting input |
| 4 | Positive supply |
| 5 | Amplifier 2 non-inverting input |
| 6 | Amplifier 2 inverting input |
| 7 | Amplifier 2 output |
| 8 | Amplifier 3 output |
| 9 | Amplifier 3 inverting input |
| 10 | Amplifier 3 non-inverting input |
| 11 | Negative supply |
| 12 | Amplifier 4 non-inverting input |
| 13 | Amplifier 4 inverting input |
| 14 | Amplifier 4 output |

### Verified Connections

| Pin | Connection |
|---:|---|
| 4 | CN1 pin 3 / +5 V |
| 11 | R6 / Q1 control stage |

The LM324 is associated with the LCD bias resistor network.

The four amplifier channels are suspected to buffer the intermediate bias voltages required by the LCD drivers.

Individual amplifier input and output connections remain to be verified.

### Reference

[Texas Instruments LM324 Reference Datasheet](https://www.ti.com/lit/ds/symlink/lm324.pdf)

The Texas Instruments datasheet is used as a functional reference for the LM324 family.

## 8. Q1 – PNP Transistor

### Identification

| Parameter | Value |
|---|---|
| SMD marking | Y2 |
| Package | SOT-23 |
| Probable component | SS8550 |
| Probable transistor type | PNP |
| Exact manufacturer | Unconfirmed |

### Reconstructed Connections

| Terminal | Physical position | Connection |
|---|---|---|
| Base | Lower right | R7 / CN1 pin 4 |
| Emitter | Upper right | R6 / U9 pin 11 |
| Collector | Left | U7 pin 5 |

Physical positions refer to the PCB rear view with CN1 located at the bottom.

### Diode Test Results

Measurements were performed with the transistor installed on the PCB.

| Positive probe | Negative probe | Reading |
|---|---|---:|
| Base | Emitter | OL |
| Base | Collector | OL |
| Emitter | Base | 0.686 V |
| Collector | Base | 0.685 V |
| Collector | Emitter | 1.901 V |
| Emitter | Collector | OL |

The measured junction characteristics support the PNP transistor hypothesis.

The collector-to-emitter reading may be influenced by surrounding circuitry.

The terminal assignments are consistent with the measured circuit connections and a candidate SS8550 pinout.

### Reference

[SS8550 SOT-23 Reference Datasheet](https://www.hornby-electronic.com/data/watermark/main/20240802/ss8550-sot-23.pdf)

## 9. X1 – Frequency Reference

| Parameter | Value |
|---|---|
| Reference designator | X1 |
| Package marking | 6.00M |
| Indicated nominal frequency | 6.00 MHz |
| Associated controller | T6963CFG |

### Observed Specification Discrepancy

The Toshiba T6963CFG datasheet specifies a maximum oscillator frequency of 5.5 MHz.

The installed frequency reference carries a 6.00M marking.

The indicated nominal frequency therefore exceeds the published controller specification by approximately 9.1%.

The actual operating frequency has not yet been measured.

Possible explanations include:

- A hardware configuration outside the published specification
- A component revision with different operating limits
- A difference between the nominal marking and actual circuit operation

Further investigation requires an oscilloscope or suitable frequency measurement equipment.

The original frequency reference remains unchanged.

## 10. Resistor Inventory

### LCD Bias and Contrast Circuit

| Reference | Marking | Nominal resistance |
|---|---|---:|
| R1 | 222 | 2.2 kΩ |
| R2 | 222 | 2.2 kΩ |
| R3 | 183 | 18 kΩ |
| R4 | 222 | 2.2 kΩ |
| R5 | 222 | 2.2 kΩ |
| R6 | 0 | 0 Ω |
| R7 | 222 | 2.2 kΩ |

### Additional Resistors

| Reference | Marking | Nominal resistance |
|---|---|---:|
| R14 | 103 | 10 kΩ |
| R16 | 222 | 2.2 kΩ |
| R17 | 150 | 15 Ω |
| R18 | 150 | 15 Ω |

### Verified Resistance Measurements

| Measurement | Result |
|---|---:|
| R1–R6 complete network | 26.8 kΩ |
| R7 | 2.19 kΩ |
| R17 and R18 parallel combination | 7.5 Ω |

## 11. Capacitors

The PCB contains a combination of polarized SMD capacitors and multilayer ceramic capacitors.

| Reference | Probable function |
|---|---|
| C1–C4 | LCD bias filtering |
| C5 | Negative supply filtering |
| C6–C9 | Charge-pump circuitry |
| C15–C16 | Controller timing or filtering |
| C17–C30 | Local supply decoupling and filtering |

The individual capacitance values and complete circuit connections remain subject to verification.

## 12. External Temperature-Dependent Component

A separate two-wire component is installed near the display frame.

| Property | Observation |
|---|---|
| Connection | Separate red/black cable pair |
| Resistance | Approximately 1.92 kΩ |
| Temperature coefficient | Positive |
| Candidate component | KTY81/210 |
| Exact identification | Pending |

The resistance increases when the encapsulated component is warmed.

This behavior is consistent with a PTC temperature sensor.

### Reference

[NXP KTY81 Series Datasheet](https://www.nxp.com/docs/en/data-sheet/KTY81_SER.pdf)

## 13. Unpopulated Components

The following PCB positions are unpopulated on the investigated sample.

- U8
- Q2
- D1
- L1
- C10–C14
- R8
- R8A
- RT
- R9
- R10
- R11
- R11A
- R12
- R13

The combination of an unpopulated inductor, diode, transistor and integrated circuit may indicate support for an alternative DC/DC converter implementation.

The unpopulated RT position may support optional temperature compensation circuitry.

Both interpretations remain unverified.

## 14. Outstanding Component Investigations

- Verify individual LCD driver configurations.
- Confirm the exact Q1 transistor type.
- Identify the exact 7660 component revision.
- Measure the actual controller oscillator frequency.
- Reconstruct all four LM324 amplifier channels.
- Determine the individual capacitor values.
- Document the configuration solder jumpers.
- Identify the external temperature sensor.
- Investigate optional PCB component configurations.

## 15. Related Documentation

- [Hardware Analysis](hardware-analysis.md)
- [Connector Pinout](pinout.md)
- [Power Supply Analysis](power-supply.md)
- [Contrast Control](contrast-control.md)
- [Backlight Analysis](backlight.md)
- [Temperature Sensor](temperature-sensor.md)

---

Investigation status: In progress

All component identifications and measurements apply to the specific PCB sample under investigation.