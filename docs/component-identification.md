# Component Identification

## 1. Overview

This document provides an inventory of the electronic
components identified on the Nely NT-G2401281A-FFSESW-NY
display module and the external components used for
the ESP32 interface prototype.

Component identification is based on:

- Physical PCB inspection
- Package markings
- PCB reference designators
- Continuity measurements
- Resistance measurements
- Semiconductor junction measurements
- Operating voltage measurements
- Available component datasheets
- Functional hardware verification

The exact component variant is documented wherever
sufficient evidence is available.

| Parameter | Value |
|---|---|
| Manufacturer | Nely Tech |
| Display model | NT-G2401281A-FFSESW-NY |
| Resolution | 240 × 128 pixels |
| PCB date marking | 201407A |
| PCB marking | E330731 |
| Flammability marking | 94V-0 |
| LCD controller | Toshiba T6963CFG |
| Host controller | ESP32 DevKit V1 |
| Hardware revision | V0.0.2 |
| Firmware revision | V0.0.7 |
| Validation date | 2026-12-31 |
| Functional status | Operational |

### 1.1 Identification Classification

| Classification | Description |
|---|---|
| Identified | Component identified through available markings |
| Confirmed | Electrical connection established by measurement |
| Functionally verified | Component function demonstrated during operation |
| Probable | Identification supported by available evidence |
| Candidate | Possible component requiring further verification |
| Unpopulated | PCB footprint without an installed component |
| Unknown | Insufficient evidence for identification |

### 1.2 Reference Designator Convention

Component designators on the original LCD PCB are
independent of those used in the external ESP32
prototype schematic.

Unless otherwise specified, sections 2 through 13
refer to the original LCD assembly.

Section 14 describes the external prototype components.

> [!IMPORTANT]
> Identical reference designators may represent different
> components on the LCD PCB and the external prototype.
>
> Original LCD Q1 is associated with contrast control.
> External Q1 is a 2N2222A hardware reset transistor.

---

## 2. Integrated Circuit Inventory

### 2.1 Original LCD PCB

| Reference | Component | Manufacturer | Function |
|---|---|---|---|
| U1 | SDN8080G | AVANT | LCD driver |
| U2 | SDN8080G | AVANT | LCD driver |
| U3 | SDN8080G | AVANT | LCD driver |
| U4 | SDN8080G | AVANT | LCD driver |
| U5 | SDN8080G | AVANT | LCD driver |
| U6 | 7660 | JRC | First voltage inverter |
| U7 | 7660 | JRC | Second voltage inverter |
| U8 | Unpopulated | — | Optional circuitry |
| U9 | LM324 | ARTSCHIP | Quad operational amplifier |
| U10 | T6963CFG | Toshiba | LCD controller |
| U11 | LY62256SL-70LL | Lyontek | Static RAM |
| Q1 | Y2 marking | Unconfirmed | Probable PNP transistor |
| Q2 | Unpopulated | — | Optional circuitry |
| X1 | 6.00M | Unconfirmed | Frequency reference |

### 2.2 Functional Verification Summary

| Component | Verification method | Result |
|---|---|---|
| U1–U5 | Visible text and graphics rendering | Collective operation verified |
| U6 | Negative output voltage measurement | PASS |
| U7 | Negative output voltage measurement | PASS |
| U9 | Bias circuit response | Partially verified |
| U10 | Status read and command execution | PASS |
| U11 | Display memory write/read test | PASS at tested addresses |
| Q1 | Junction tests and contrast response | Partially verified |
| X1 | Functional controller operation | Frequency unverified |

Successful display operation confirms the combined
functionality of the main LCD circuitry.

Individual component characteristics have not been
independently qualified in all operating conditions.

---

## 3. U10 – Toshiba T6963CFG

### 3.1 Identification

| Parameter | Value |
|---|---|
| Manufacturer | Toshiba |
| Part number | T6963CFG |
| Component type | Dot-matrix LCD controller |
| Host interface | 8-bit parallel |
| Operating voltage | 4.5–5.5 V |
| Maximum external memory | 64 KiB |
| Integrated character generator | Yes |
| External graphics memory | Supported |
| Maximum specified oscillator frequency | 5.5 MHz |

### 3.2 Functional Description

The T6963CFG provides the main communication interface
between the external host and the LCD module.

The controller manages:

- External display memory
- Text and graphics areas
- Character generation
- Display timing
- Cursor control
- LCD driver synchronization
- Parallel host communication
- Controller status reporting
- Display memory address management

### 3.3 Relevant Pin Assignment

| U10 Pin | Signal | PCB connection | ESP32 board pin |
|---:|---|---|---|
| 1 | /HALT | Further verification required | — |
| 2 | /RESET | CN1 pin 9 | D22 via external Q1 |
| 8 | FS0 | GND | — |
| 9 | FS1 | CN1 pin 18 | GND |
| 10 | D0 | CN1 pin 10 | D13 |
| 11 | D1 | CN1 pin 11 | D14 |
| 12 | D2 | CN1 pin 12 | D25 |
| 13 | D3 | CN1 pin 13 | D26 |
| 14 | D4 | CN1 pin 14 | D27 |
| 15 | D5 | CN1 pin 15 | D32 |
| 16 | D6 | CN1 pin 16 | D33 |
| 17 | D7 | CN1 pin 17 | D23 |
| 18 | /WR | CN1 pin 5 | D18 |
| 19 | /RD | CN1 pin 6 | D4 |
| 20 | /CE | CN1 pin 7 | D19 |
| 21 | C/D | CN1 pin 8 | D21 |

### 3.4 Electrical Characteristics

| Parameter | Value |
|---|---:|
| Minimum operating supply voltage | 4.5 V |
| Typical supply voltage | 5.0 V |
| Maximum operating supply voltage | 5.5 V |
| Minimum HIGH input voltage | VDD − 2.2 V |
| Maximum LOW input voltage | 0.8 V |
| Minimum HIGH input at 5 V | 2.8 V |

The ESP32 interface was successfully operated using
3.3 V logic and external resistor networks.

Electrical margins across supply tolerances,
temperature and component variations remain subject
to further evaluation.

### 3.5 Functional Verification

The following operations were successfully demonstrated
using the ESP32 diagnostic firmware.

| Operation | Result |
|---|---|
| Hardware reset | PASS |
| Status register access | PASS |
| Command transmission | PASS |
| Data transmission | PASS |
| Bidirectional communication | PASS |
| External memory addressing | PASS |
| Display memory write | PASS |
| Display memory read | PASS |
| Text rendering | PASS |
| Graphics rendering | PASS |

### 3.6 Controller Status Observations

The initial status register investigation produced
the following values.

| Status | Binary representation |
|---|---|
| 0x23 | 00100011 |
| 0xA3 | 10100011 |
| 0x2B | 00101011 |

The following readiness bits were evaluated during
standard command and data transfers.

| Bit | Function | Required state |
|---|---|---|
| STA0 | Command execution capability | HIGH |
| STA1 | Data read/write capability | HIGH |

The implemented readiness check evaluates the two
least significant status bits.

```cpp
(status & 0x03) == 0x03
```

### 3.7 Status Scan Results

| Parameter | Result |
|---|---:|
| Status samples | 20 |
| Ready samples | 20 |
| All LOW samples | 0 |
| All HIGH samples | 0 |
| Other samples | 0 |
| Successful readiness checks | 100% |

These results demonstrated repeatable communication
with the LCD controller during the recorded scan.

### 3.8 Current Display Configuration

| Parameter | Value |
|---|---|
| FS0 | LOW |
| FS1 | LOW |
| Character dimensions | 8 × 8 pixels |
| Visible text columns | 30 |
| Visible text rows | 16 |
| Graphics width | 240 pixels |
| Graphics height | 128 pixels |
| Graphics bytes per row | 30 |
| Graphics memory requirement | 3840 bytes |

### 3.9 Reference

[Toshiba T6963CFG Datasheet](https://www.ims-refacciones-industriales.com/datasheet/T6963CFG.pdf)

---

## 4. U11 – Lyontek LY62256SL-70LL

### 4.1 Identification

| Parameter | Value |
|---|---|
| Manufacturer | Lyontek |
| Part number | LY62256SL-70LL |
| Memory type | Asynchronous SRAM |
| Organization | 32,768 × 8 bits |
| Total capacity | 32 KiB |
| Total capacity in bits | 256 Kibit |
| Access time | 70 ns |
| Package | 28-pin SOP |

### 4.2 Functional Description

The SRAM provides external display memory for
the Toshiba LCD controller.

The native monochrome framebuffer requires:

$$
Memory = \frac{240 \times 128}{8}
$$

$$
Memory = 3840\ bytes
$$

The remaining memory can potentially be used for:

- Additional graphics pages
- Text areas
- Custom character storage
- Display buffers
- Alternative display layouts

The available memory depends on the controller
configuration and physical address connections.

### 4.3 Verified Connections

| SRAM pin | Signal | Connection | Resistance |
|---:|---|---|---:|
| 14 | VSS | CN1 pin 2 | 0.1 Ω |
| 28 | VCC | CN1 pin 3 | 0.1 Ω |

These measurements provided the initial reference
points for identifying the display power supply
connections.

### 4.4 Implemented Memory Layout

The diagnostic firmware uses the following memory
configuration for 30-column operation.

| Memory region | Start address | End address | Size |
|---|---|---|---:|
| Text area | 0x0000 | 0x01DF | 480 bytes |
| Diagnostic RAM test | 0x0300 | 0x030F | 16 bytes |
| Graphics area | 0x0400 | 0x12FF | 3840 bytes |

The diagnostic test region is separate from the
configured visible text and graphics areas.

### 4.5 Functional SRAM Verification

The external memory was accessed through the
T6963CFG controller.

Sixteen different test patterns were written to
memory and subsequently read back.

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

### 4.6 Test Summary

| Parameter | Result |
|---|---:|
| Test patterns | 16 |
| Successful comparisons | 16 |
| Failed comparisons | 0 |
| Final controller status | 0x2B |
| Overall result | PASS |

The test demonstrated successful memory access through
the LCD controller and successful transmission of
all eight data bits.

The complete 32 KiB address range has not yet been
independently verified.

Additional testing is required to identify possible
address mirroring or inaccessible memory regions.

### 4.7 Reference

[Lyontek LY62256 Datasheet](https://www.lyontek.com.tw/pdf/lp/LY62256-3.0.pdf)

---

## 5. U1–U5 – AVANT SDN8080G

### 5.1 Identification

| Parameter | Value |
|---|---|
| Manufacturer | AVANT Electronics |
| Part number | SDN8080G |
| Quantity | 5 |
| Component type | Common/segment LCD driver |
| Output channels per device | 80 |
| Total available output channels | 400 |
| Logic supply range | 2.7–5.5 V |
| LCD bias voltage range | 6–28 V |
| Supported duty cycle | 1/64–1/256 |
| External bias levels | 4 |

### 5.2 Functional Description

The SDN8080G is designed for large dot-matrix STN
LCD applications.

Each device can operate as either a common driver
or a segment driver depending on its hardware configuration.

### 5.3 Probable Driver Distribution

The native display resolution requires 240 segment
outputs and 128 common outputs.

A possible configuration is:

| Function | Quantity | Available outputs |
|---|---:|---:|
| Segment drivers | 3 | 240 |
| Common drivers | 2 | 160 |
| Total | 5 | 400 |

This distribution is consistent with the number
of installed driver ICs.

The individual driver assignments have not yet
been verified through mode-selection pin measurements.

### 5.4 LCD Bias Considerations

The manufacturer's specified LCD bias voltage range
is 6–28 V.

The previously calculated resistor network voltage
difference of 4.27 V was below this range.

Subsequent testing established a functional manual
contrast setting using an external negative voltage.

| Parameter | Observation |
|---|---|
| Negative voltage source | CN1 pin 20 |
| Unloaded negative voltage | Approximately −14.2 V |
| Contrast control | CN1 pin 4 |
| First faint display content | Approximately −11.1 V |
| Clearly readable display | Approximately −12.4 V |

The actual voltage between the LCD driver supply
terminals remains to be measured.

The driver IC operating limits must not be interpreted
as the rated operating voltage of the LCD panel.

### 5.5 Functional Verification

Successful operation was demonstrated through visible
text and graphical display content.

The collective operation of the installed driver
circuitry has therefore been established.

Individual driver outputs and the complete pixel
matrix have not yet been independently tested.

### 5.6 Reference

[AVANT SDN8080G Datasheet](https://www.displayfuture.com/Display/datasheet/controller/SDN8080G.pdf)

---

## 6. U6 and U7 – JRC 7660

### 6.1 Identification

| Parameter | Value |
|---|---|
| Package marking | 7660 |
| Manufacturer marking | JRC |
| Quantity | 2 |
| Component type | Switched-capacitor voltage converter |
| Package | 8-pin SMD |

The NJU7660 family is used as a technical reference.

The exact installed component revision remains unconfirmed.

### 6.2 Relevant Pin Functions

| Pin | Function |
|---:|---|
| 2 | CAP+ |
| 3 | GND / Local reference |
| 4 | CAP− |
| 5 | Voltage output |
| 6 | Voltage regulator configuration |
| 7 | Oscillator |
| 8 | Positive supply |

### 6.3 Verified Circuit Connections

| Connection | Status |
|---|---|
| U6 pin 8 → CN1 pin 3 | Confirmed |
| U7 pin 8 → CN1 pin 3 | Confirmed |
| U6 pin 3 → CN1 pin 2 | Confirmed |
| U7 pin 3 → U6 pin 5 | Confirmed |
| U7 pin 5 → Q1 single terminal | Confirmed |

### 6.4 Measured Operating Voltages

| Measurement point | Voltage relative to logic ground |
|---|---:|
| U6 pin 8 | +5 V nominal |
| U6 pin 5 | Approximately −5 V |
| U7 pin 8 | +5 V nominal |
| U7 pin 3 | Approximately −5 V |
| U7 pin 5 | −14.8 V |

The measured configuration is consistent with
cascaded negative voltage generation.

The second converter operates with an effective
supply difference of approximately 10 V between
its positive supply and local reference under
nominal conditions.

### 6.5 Functional Architecture

```mermaid
flowchart TD
    VDD["CN1.3 Positive Supply"]
    GND["CN1.2 Logic Ground"]
    U6["U6 JRC 7660"]
    NEG5["Approximately -5 V"]
    U7["U7 JRC 7660"]
    NEG15["Approximately -15 V"]
    Q1["Internal Q1 Bias Control"]
    BIAS["LCD Bias Network"]

    VDD --> U6
    GND --> U6

    U6 --> NEG5
    NEG5 --> U7
    VDD --> U7

    U7 --> NEG15
    NEG15 --> Q1
    Q1 --> BIAS
```

### 6.6 External Negative Voltage Output

Further investigation identified CN1 pin 20 as
an externally accessible negative voltage output.

| Measurement | Result |
|---|---:|
| CN1 pin 20 unloaded | −14.2 V |
| CN1 pin 20 during one loaded test | −13.67 V |
| U7 pin 5 during initial testing | −14.8 V |

These measurements were taken under different
operating conditions.

The exact electrical routing between U7 and
CN1 pin 20 remains to be documented.

The available negative voltage was successfully
used for external contrast adjustment.

No additional negative voltage converter was required
for the tested prototype.

### 6.7 References

- [Nisshinbo NJU7660A Product Information](https://www.nisshinbo-microdevices.co.jp/en/products/charge-pump/spec/?product=nju7660a)
- [Nisshinbo NJU7660A Datasheet](https://www.nisshinbo-microdevices.co.jp/en/pdf/datasheet/NJU7660A_E.pdf)

---

## 7. U9 – LM324

### 7.1 Identification

| Parameter | Value |
|---|---|
| Manufacturer marking | ARTSCHIP |
| Part number | LM324 |
| Component type | Quad operational amplifier |
| Amplifier channels | 4 |
| Package | 14-pin SMD |

### 7.2 Pin Assignment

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

### 7.3 Verified Connections

| Pin | Connection |
|---:|---|
| 4 | CN1 pin 3 / +5 V |
| 11 | Internal R6 / Q1 control stage |

The LM324 is associated with the LCD bias resistor
network.

The four amplifier channels are suspected to buffer
the intermediate bias voltages required by the LCD drivers.

Individual amplifier input and output connections
remain to be verified.

### 7.4 Observed Supply Conditions

| Test condition | Positive supply | Negative supply at pin 11 |
|---|---:|---:|
| Floating contrast input | +5.00 V | Approximately +4.85 V |
| 100 kΩ pull-down | +5.00 V nominal | Approximately +0.73 V |
| Functional contrast setting | Not recorded | Not recorded |

The early measurements demonstrate that the negative
supply potential of U9 changes with the contrast
control circuit.

The operating voltages at the final contrast setting
remain to be measured.

### 7.5 Outstanding Verification

- Measure all four amplifier output voltages.
- Identify the individual resistor divider connections.
- Identify the corresponding LCD driver bias connections.
- Verify the amplifier supply at the functional contrast setting.
- Establish the actual amplifier configuration.

### 7.6 Reference

[Texas Instruments LM324 Reference Datasheet](https://www.ti.com/lit/ds/symlink/lm324.pdf)

The Texas Instruments datasheet is used as a functional
reference for the LM324 family.

---

## 8. Q1 – LCD Bias Control Transistor

### 8.1 Identification

| Parameter | Value |
|---|---|
| SMD marking | Y2 |
| Package | SOT-23 |
| Candidate component | SS8550 |
| Probable transistor type | PNP |
| Exact manufacturer | Unconfirmed |
| Circuit function | LCD bias control |

### 8.2 Reconstructed Connections

| Probable terminal | Physical position | Connection |
|---|---|---|
| Base | Lower right | R7 / CN1 pin 4 |
| Emitter | Upper right | R6 / U9 pin 11 |
| Collector | Left | U7 pin 5 |

Physical positions refer to the PCB rear view
with CN1 located at the bottom.

The collector and emitter assignments remain provisional.

### 8.3 Diode Test Results

Measurements were performed with the transistor
installed on the PCB.

| Positive probe | Negative probe | Reading |
|---|---|---:|
| Base | Emitter | OL |
| Base | Collector | OL |
| Emitter | Base | 0.686 V |
| Collector | Base | 0.685 V |
| Collector | Emitter | 1.901 V |
| Emitter | Collector | OL |

The measured junction characteristics support the
PNP transistor hypothesis.

The collector-to-emitter reading may be influenced
by surrounding circuitry.

The terminal assignments are consistent with the
reconstructed circuit and a candidate SS8550 pinout.

### 8.4 Functional Verification

The following observations support the proposed
bias control function.

| Test configuration | Contrast input | Internal R6 potential |
|---|---:|---:|
| Floating input | +3.40 V | +4.85 V |
| External 100 kΩ pull-down | +0.14 V | +0.73 V |

Subsequent negative contrast adjustment produced
visible display content.

The electrical response confirms the functionality
of the overall contrast control circuit.

The exact transistor variant remains unidentified.

### 8.5 Reference

[SS8550 SOT-23 Reference Datasheet](https://www.hornby-electronic.com/data/watermark/main/20240802/ss8550-sot-23.pdf)

The reference datasheet describes a candidate component.

The installed transistor has not been conclusively
identified as an SS8550.

---

## 9. X1 – Frequency Reference

### 9.1 Identification

| Parameter | Value |
|---|---|
| Reference designator | X1 |
| Package marking | 6.00M |
| Indicated nominal frequency | 6.00 MHz |
| Associated controller | T6963CFG |
| Actual operating frequency | Unverified |

### 9.2 Observed Specification Discrepancy

The Toshiba T6963CFG datasheet specifies a maximum
oscillator frequency of 5.5 MHz.

The installed frequency reference carries a 6.00M marking.

The indicated nominal frequency therefore exceeds
the published controller specification by approximately
9.1%.

$$
Deviation = \frac{6.00-5.50}{5.50} \times 100
$$

$$
Deviation \approx 9.09\%
$$

The actual operating frequency has not yet been measured.

Possible explanations include:

- A hardware configuration outside the published specification.
- A component revision with different operating limits.
- A difference between nominal marking and actual circuit operation.

### 9.3 Functional Observations

The LCD controller successfully executed the following
operations with the original frequency reference installed.

- Hardware reset
- Status register access
- Command processing
- Display memory access
- Text rendering
- Graphics rendering

Functional operation does not establish compliance
with the specified oscillator frequency range.

Further investigation requires an oscilloscope or
suitable frequency measurement equipment.

The original frequency reference remains unchanged.

---

## 10. Resistor Inventory

### 10.1 LCD Bias and Contrast Circuit

| Reference | Marking | Nominal resistance |
|---|---|---:|
| R1 | 222 | 2.2 kΩ |
| R2 | 222 | 2.2 kΩ |
| R3 | 183 | 18 kΩ |
| R4 | 222 | 2.2 kΩ |
| R5 | 222 | 2.2 kΩ |
| R6 | 0 | 0 Ω |
| R7 | 222 | 2.2 kΩ |

### 10.2 Additional Resistors

| Reference | Marking | Nominal resistance |
|---|---|---:|
| R14 | 103 | 10 kΩ |
| R16 | 222 | 2.2 kΩ |
| R17 | 150 | 15 Ω |
| R18 | 150 | 15 Ω |

### 10.3 Verified Resistance Measurements

| Measurement | Result |
|---|---:|
| R1–R6 complete network | 26.8 kΩ |
| R7 | 2.19 kΩ |
| R17 and R18 parallel combination | 7.5 Ω |
| CN1 pin 19 → LED anode | 7.7 Ω |

### 10.4 Bias Resistor Network

The bias resistor network consists of four 2.2 kΩ
resistors and one 18 kΩ resistor.

$$
R_{TOTAL} = 4 \times 2200 + 18000
$$

$$
R_{TOTAL} = 26800\,\Omega
$$

The calculated resistance corresponds to the measured
total resistance of 26.8 kΩ.

### 10.5 Backlight Resistor Network

R17 and R18 are connected in parallel.

$$
R_{EQ} = \frac{15 \times 15}{15+15}
$$

$$
R_{EQ} = 7.5\,\Omega
$$

| Parameter | Observation |
|---|---|
| Individual resistance | 15 Ω |
| Equivalent resistance | 7.5 Ω |
| Measured package length | Approximately 3.0 mm |
| Measured package width | Approximately 1.6 mm |
| Probable package | 1206 |
| Actual power rating | Unknown |

The resistor network is electrically active when
the backlight is supplied through CN1 pin 19.

The external A/K cable bypasses this resistor network.

The current ESP32 prototype uses the external
backlight cable with a separate series resistor.

See [Backlight Investigation](backlight.md).

---

## 11. Capacitors

The PCB contains a combination of polarized SMD
capacitors and multilayer ceramic capacitors.

| Reference | Probable function |
|---|---|
| C1–C4 | LCD bias filtering |
| C5 | Negative supply filtering |
| C6–C9 | Charge-pump circuitry |
| C15–C16 | Controller timing or filtering |
| C17–C30 | Local supply decoupling and filtering |

The individual capacitance values and complete
circuit connections remain subject to verification.

### 11.1 Functional Assessment

The successful operation of the internal charge pumps
and the LCD controller demonstrates functional operation
of the associated circuitry under the tested conditions.

The individual capacitors have not been independently
characterized.

### 11.2 Outstanding Parameters

- Capacitance
- Voltage rating
- Dielectric type
- Equivalent series resistance
- Leakage current
- Exact circuit assignment
- Aging-related degradation

No individual capacitor failure has been confirmed.

---

## 12. External Temperature-Dependent Component

A separate two-wire component is installed near
the display frame.

### 12.1 Identification

| Property | Observation |
|---|---|
| Connection | Separate red/black cable pair |
| Resistance | Approximately 1.92 kΩ |
| Temperature coefficient | Positive |
| Candidate component | KTY81/210 |
| Exact identification | Pending |
| Prototype connection | Unconnected |

The resistance increases when the encapsulated
component is warmed.

This behavior is consistent with a PTC temperature
sensor.

The exact temperature characteristic has not been
established.

### 12.2 Schematic Assignment

| Schematic pin | Signal | Wire |
|---:|---|---|
| 23 | TEMP_R | Red |
| 24 | TEMP_B | Black |

These pin numbers correspond to the custom EasyEDA
display symbol.

They are independent of the physical CN1 connector.

### 12.3 Potential Future Applications

- Display temperature monitoring.
- Temperature-dependent contrast adjustment.
- Automatic contrast compensation.
- Temperature logging.
- Thermal characterization.

No temperature sensor interface is implemented
in hardware revision V0.0.2.

### 12.4 Reference

[NXP KTY81 Series Datasheet](https://www.nxp.com/docs/en/data-sheet/KTY81_SER.pdf)

The KTY81/210 remains a candidate identification.

---

## 13. Unpopulated Components

The following PCB positions were identified as
unpopulated on the investigated sample.

| Reference | Component category |
|---|---|
| U8 | Integrated circuit |
| Q2 | Transistor |
| D1 | Diode |
| L1 | Inductor |
| C10 | Capacitor |
| C11 | Capacitor |
| C12 | Capacitor |
| C13 | Capacitor |
| C14 | Capacitor |
| R8 | Resistor |
| R8A | Resistor |
| RT | Temperature-dependent resistor position |
| R9 | Resistor |
| R10 | Resistor |
| R11 | Resistor |
| R11A | Resistor |
| R12 | Resistor |
| R13 | Resistor |

### 13.1 Possible Alternative Voltage Converter

The combination of an unpopulated inductor, diode,
transistor and integrated circuit may indicate support
for an alternative DC/DC converter implementation.

The exact configuration remains unknown.

### 13.2 Possible Temperature Compensation

The unpopulated RT position may support optional
temperature compensation circuitry.

Its relationship to the separate temperature-dependent
component has not been established.

### 13.3 Configuration Jumpers

| Reference | Observation |
|---|---|
| J3 | Open, associated with contrast circuitry |
| J7 | Located near backlight resistor network |
| J8 | Located near backlight connection |
| J5, J6, J9, J10 | Further investigation required |

No configuration jumper modifications were required
to achieve functional display operation.

---

## 14. External ESP32 Prototype Components

This section documents the external hardware used
in the ESP32 interface schematic V0.0.2.

All reference designators in this section refer
to the external EasyEDA schematic.

### 14.1 U1 – ESP32 DevKit V1

| Parameter | Value |
|---|---|
| Board designation | ESP32 DEVKITV1 |
| Header configuration | 30 pins |
| Processor | ESP32-D0WD-V3 |
| Silicon revision | 3.1 |
| CPU architecture | Xtensa |
| CPU cores | 2 |
| PlatformIO CPU configuration | 240 MHz |
| Flash capacity | 4 MB |
| Flash manufacturer ID | 0x5E |
| Flash device ID | 0x4016 |
| Crystal frequency | 40 MHz |
| Logic voltage | 3.3 V |
| USB connector | USB-C |
| USB-to-UART bridge | CP2102 |
| Board power source | USB-C |

Processor and flash identification were obtained
through esptool during firmware development.

### 14.2 LCD1 – Nely Display Module

| Parameter | Value |
|---|---|
| Manufacturer | Nely Tech |
| Model | NT-G2401281A-FFSESW-NY |
| Controller | Toshiba T6963CFG |
| Resolution | 240 × 128 |
| Display memory | 32 KiB installed SRAM |
| Logic supply | +5 V |
| Interface | 8-bit bidirectional |
| Backlight | White LED |
| Contrast adjustment | External trimmer |
| Negative voltage generation | Internal |

### 14.3 PSU1 – ELEGOO Breadboard Power Supply

| Parameter | Configuration |
|---|---|
| Manufacturer marking | ELEGOO |
| Input marking | 6.5–9 V |
| Output selection | 5 V / 3.3 V |
| Used output | 5 V |
| External 3.3 V output | Unused |
| Adjustable current limitation | No |
| Ground | Common with ESP32 |

The supply module provides power to the LCD logic
and LED backlight.

The ESP32 remains powered independently through USB-C.

### 14.4 Q1 – Hardware Reset Transistor

| Parameter | Value |
|---|---|
| Component marking | 2N2222A |
| Component type | NPN bipolar transistor |
| Package | TO-92 style |
| Function | Inverted LCD hardware reset |
| Control signal | ESP32 D22 |
| Collector connection | CN1 pin 9 |
| Emitter connection | GND |
| Base resistor | R3 – 1 kΩ |
| Base pull-down | R4 – 100 kΩ |

#### Junction Measurements

| Measurement | Result |
|---|---:|
| Forward junction 1 | 0.694 V |
| Forward junction 2 | 0.693 V |
| Remaining tested combinations | Overrange |

#### Functional Measurements

| ESP32 D22 | LCD RESET_N | Function |
|---|---:|---|
| LOW | 4.88 V | Reset inactive |
| HIGH | 0.04 V | Reset active |

The external transistor successfully provides an
inverted active-LOW reset signal.

The physical terminal assignment must be verified
against the actual component before PCB footprint
selection.

### 14.5 PR1 – Contrast Adjustment

| Parameter | Value |
|---|---|
| Component type | Adjustable trimmer |
| Marking | W104 |
| Nominal resistance | 100 kΩ |
| Upper terminal | GND |
| Wiper | CN1 pin 4 |
| Lower terminal | R2 |
| Series resistor | 10 kΩ |
| Negative voltage source | CN1 pin 20 |
| Functional contrast setting | Approximately −12.4 V |

The contrast circuit was successfully verified through
visible text and graphical display operation.

### 14.6 External Resistor Inventory

| Reference | Resistance | Function |
|---|---:|---|
| R1 | 10 Ω | Backlight current limitation |
| R2 | 10 kΩ | Contrast adjustment network |
| R3 | 1 kΩ | Reset transistor base resistor |
| R4 | 100 kΩ | Reset transistor base pull-down |
| R5 | 1 kΩ | RD series resistor |
| R6 | 10 kΩ | RD pull-up to ESP32 3.3 V |
| R7 | 5 kΩ | D0 series resistor |
| R8 | 10 kΩ | D0 pull-down |
| R9 | 5 kΩ | D1 series resistor |
| R10 | 10 kΩ | D1 pull-down |
| R11 | 5 kΩ | D2 series resistor |
| R12 | 10 kΩ | D2 pull-down |
| R13 | 10 kΩ | D3 pull-down |
| R14 | 5 kΩ | D3 series resistor |
| R15 | 10 kΩ | D4 pull-down |
| R16 | 5 kΩ | D4 series resistor |
| R17 | 10 kΩ | D5 pull-down |
| R18 | 5 kΩ | D5 series resistor |
| R19 | 10 kΩ | D6 pull-down |
| R20 | 5 kΩ | D6 series resistor |
| R21 | 10 kΩ | D7 pull-down |
| R22 | 5 kΩ | D7 series resistor |
| R23 | 1 kΩ | WR series resistor |
| R24 | 1 kΩ | CE series resistor |
| R25 | 1 kΩ | C/D series resistor |

The data bus series resistors are documented as
5 kΩ according to the prototype schematic.

A resistance of approximately 5.07 kΩ was measured
during component selection.

The exact nominal resistor series and tolerance
remain to be confirmed.

### 14.7 Breadboard Resistor Substitution

The following three schematic resistors were implemented
using two parallel 2 kΩ resistors per signal.

| Schematic reference | Breadboard implementation | Equivalent resistance |
|---|---|---:|
| R23 | 2 × 2 kΩ parallel | 1 kΩ |
| R24 | 2 × 2 kΩ parallel | 1 kΩ |
| R25 | 2 × 2 kΩ parallel | 1 kΩ |

$$
R_{EQ} = \frac{2000 \times 2000}{2000 + 2000}
$$

$$
R_{EQ} = 1000\,\Omega
$$

The EasyEDA schematic represents the equivalent
electrical resistance.

### 14.8 Components Not Required for Prototype Operation

The following previously considered components
were not required for the demonstrated breadboard
configuration.

- 74HCT245 data buffer
- 74HCT245 control buffer
- External negative voltage converter
- External display memory
- Additional microcontroller
- Electronic contrast controller
- PWM backlight driver

The suitability of active logic-level translation
will be reconsidered during dedicated PCB development.

---

## 15. Prototype Bill of Materials

### 15.1 Main Components

| Quantity | Reference | Component |
|---:|---|---|
| 1 | U1 | ESP32 DevKit V1, 30-pin |
| 1 | LCD1 | Nely NT-G2401281A-FFSESW-NY |
| 1 | PSU1 | ELEGOO breadboard power supply |
| 1 | Q1 | 2N2222A NPN transistor |
| 1 | PR1 | 100 kΩ trimmer W104 |

### 15.2 Schematic Resistor Quantities

| Resistance | Quantity | References |
|---:|---:|---|
| 10 Ω | 1 | R1 |
| 1 kΩ | 5 | R3, R5, R23–R25 |
| 5 kΩ | 8 | R7, R9, R11, R14, R16, R18, R20, R22 |
| 10 kΩ | 10 | R2, R6, R8, R10, R12, R13, R15, R17, R19, R21 |
| 100 kΩ | 1 | R4 |
| **Total** | **25** | R1–R25 |

### 15.3 Physical Breadboard Resistor Quantities

Accounting for the parallel resistor substitutions:

| Resistance | Quantity |
|---:|---:|
| 10 Ω | 1 |
| 1 kΩ | 2 |
| 2 kΩ | 6 |
| 5 kΩ | 8 |
| 10 kΩ | 10 |
| 100 kΩ | 1 |
| **Total** | **28** |

The physical resistor count assumes that all remaining
resistors are implemented individually as documented
in the schematic.

### 15.4 Additional Development Hardware

| Component | Purpose |
|---|---|
| Breadboard | Temporary circuit assembly |
| Jumper wires | Signal and power connections |
| USB-C data cable | Programming and ESP32 power |
| External DC supply | Breadboard supply input |
| BENNING MM 3 | Electrical characterization |

### 15.5 PCB Development Considerations

The prototype bill of materials documents the
functional breadboard configuration.

The following parameters require evaluation before
creating a production PCB bill of materials.

- Resistor nominal values and tolerances.
- Resistor power ratings.
- SMD package selection.
- Transistor manufacturer and terminal assignment.
- Trimmer footprint and adjustment accessibility.
- ESP32 header spacing.
- Display connector dimensions.
- Power supply regulation.
- Logic-level compatibility.
- Backlight current regulation.
- Decoupling requirements.
- Mechanical mounting positions.

The current bill of materials is intended for
prototype documentation.

---

## 16. System Architecture

### 16.1 Original LCD Assembly

```mermaid
flowchart TD
    HOST["External Host Interface"]
    CTRL["U10 Toshiba T6963CFG"]
    RAM["U11 Lyontek 32 KiB SRAM"]
    DRV["U1–U5 AVANT LCD Drivers"]
    PANEL["240 × 128 LCD Panel"]

    SUPPLY["External 5 V"]
    U6["U6 7660"]
    U7["U7 7660"]
    Q1["Internal Q1"]
    DIV["Bias Resistor Network"]
    LM["U9 LM324"]
    V0["CN1.4 Contrast Input"]

    HOST <--> CTRL
    CTRL <--> RAM
    CTRL --> DRV
    DRV --> PANEL

    SUPPLY --> U6
    U6 --> U7
    SUPPLY --> U7
    U7 --> Q1

    V0 --> Q1
    Q1 --> DIV
    DIV --> LM
    LM --> DRV
```

The diagram represents the reconstructed functional
relationships between the identified components.

Individual bias amplifier connections and LCD driver
assignments remain partially unverified.

### 16.2 External Prototype Assembly

```mermaid
flowchart TD
    USB["USB-C"]
    ESP["ESP32 DevKit V1"]
    LCD["Nely LCD Module"]
    DATA["8 Data Resistor Networks"]
    CTRL["Control Resistors"]
    RESET["2N2222A Reset Circuit"]
    PSU["External 5 V"]
    BACKLIGHT["LED Backlight"]
    R1["R1 10 Ω"]
    CONTRAST["PR1 and R2"]

    USB --> ESP

    ESP <--> DATA
    DATA <--> LCD

    ESP --> CTRL
    CTRL --> LCD

    ESP --> RESET
    RESET --> LCD

    PSU --> LCD
    PSU --> R1
    R1 --> BACKLIGHT

    LCD -->|VEE| CONTRAST
    CONTRAST -->|V0| LCD
```

Common ground connections and individual support
components are omitted for clarity.

---

## 17. Outstanding Component Investigations

### 17.1 Original LCD PCB

- [x] Identify the LCD controller.
- [x] Identify the external SRAM.
- [x] Identify the LCD driver family.
- [x] Identify the voltage converter family.
- [x] Identify the operational amplifier family.
- [x] Identify the bias resistor network.
- [x] Identify the backlight resistor network.
- [x] Identify the external negative voltage output.
- [ ] Verify individual LCD driver configurations.
- [ ] Confirm the exact internal Q1 transistor type.
- [ ] Identify the exact 7660 component revision.
- [ ] Measure the actual controller oscillator frequency.
- [ ] Reconstruct all four LM324 amplifier channels.
- [ ] Determine the individual capacitor values.
- [ ] Document configuration solder jumpers.
- [ ] Identify the external temperature sensor.
- [ ] Investigate optional PCB component configurations.

### 17.2 External Prototype

- [x] Identify ESP32 processor and flash capacity.
- [x] Verify external reset transistor operation.
- [x] Verify the passive data bus interface.
- [x] Verify manual contrast adjustment.
- [x] Verify fixed backlight operation.
- [x] Establish functional display communication.
- [x] Verify display memory read/write operation.
- [ ] Verify the complete SRAM address range.
- [ ] Establish final resistor specifications.
- [ ] Establish permanent backlight current regulation.
- [ ] Evaluate active logic-level translation.
- [ ] Select permanent PCB component packages.
- [ ] Verify mechanical dimensions and footprints.
- [ ] Perform extended stability testing.

---

## 18. Related Documentation

- [Hardware Analysis](hardware-analysis.md)
- [Connector Pinout](pinout.md)
- [Power Supply Analysis](power-supply.md)
- [Contrast Control](contrast-control.md)
- [Backlight Analysis](backlight.md)
- [Temperature Sensor](temperature-sensor.md)
- [ESP32 Integration](esp32-integration.md)
- [Test Results](test-results.md)

### Hardware Documentation

- [Hardware Test Setup V0.0.2 – PDF](../hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.pdf)
- [Hardware Test Setup V0.0.2 – PNG](../hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.png)

### Firmware

- [GPIO Definitions](../firmware/Nely_ESP32/include/pins.h)
- [Diagnostic Firmware](../firmware/Nely_ESP32/src/main.cpp)
- [PlatformIO Configuration](../firmware/Nely_ESP32/platformio.ini)

---

**Investigation status:** Main components identified and functional prototype verified.

**Hardware revision:** V0.0.2

**Firmware revision:** V0.0.7

**Last updated:** 2026-12-31

All component identifications and measurements apply
to the specific PCB sample under investigation.