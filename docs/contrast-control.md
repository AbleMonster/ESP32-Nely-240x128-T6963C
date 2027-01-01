# LCD Contrast Control Investigation

## 1. Overview

This document describes the investigation, electrical reconstruction
and functional validation of the LCD contrast control circuitry
of the Nely NT-G2401281A-FFSESW-NY display module.

The original host controller and manufacturer-specific circuit
schematics were unavailable during the investigation.

The investigation initially focused on determining how the
externally accessible contrast control input influences the
internally generated LCD bias voltages.

Functional manual contrast adjustment has subsequently been
demonstrated using the internally generated negative voltage
available at CN1 pin 20.

| Parameter | Value |
|---|---|
| Manufacturer | Nely Tech |
| Display | NT-G2401281A-FFSESW-NY |
| Resolution | 240 × 128 pixels |
| Controller | Toshiba T6963CFG |
| Host controller | ESP32 DevKit V1 |
| Hardware revision | V0.0.2 |
| Firmware revision | V0.0.7 |
| Validation date | 2026-12-31 |
| Contrast adjustment | Manual |
| Functional status | PASS |

### 1.1 Investigation Objectives

- Reconstruct the contrast control signal path.
- Identify the transistor-based control stage.
- Characterize the internal negative voltage supply.
- Determine the relationship between CN1 pin 4 and the LCD bias network.
- Identify the negative voltage output.
- Establish a functional external contrast adjustment circuit.
- Verify contrast adjustment using initialized display content.
- Evaluate future ESP32-based electronic contrast control.

---

## 2. Investigation Status

| Investigation | Status |
|---|---|
| External contrast input identified | Confirmed |
| Control resistor identified | Confirmed |
| Transistor junction characteristics | Measured |
| Transistor polarity | Probable PNP |
| Exact transistor identification | Pending |
| Internal negative supply | Confirmed |
| External negative voltage output | Confirmed |
| Bias resistor network | Confirmed |
| Contrast input response | Confirmed |
| Original external control circuit | Unknown |
| Functional contrast operating point | Verified |
| Manufacturer-rated panel voltage | Unverified |
| Manual contrast adjustment | PASS |
| ESP32 display communication | PASS |
| Text rendering | PASS |
| Graphics rendering | PASS |
| Temperature compensation | Pending |
| Electronic contrast adjustment | Pending |

---

## 3. Identified Components

### 3.1 Original LCD PCB

The following designators refer exclusively to the components
mounted on the original display PCB.

| Reference | Component | Function |
|---|---|---|
| CN1 pin 4 | V0 | External contrast control input |
| CN1 pin 20 | VEE | Negative voltage output |
| CN2 pin 4 | Alternative connection | Contrast control input |
| J3 | Configuration solder jumper | Function under investigation |
| R7 | 2.2 kΩ resistor | Transistor base resistor |
| Q1 | Probable PNP transistor | Bias voltage control |
| U6 | JRC 7660 | First voltage inverter |
| U7 | JRC 7660 | Second voltage inverter |
| R6 | 0 Ω resistor | Bias supply connection |
| R1–R5 | Resistor network | Bias voltage distribution |
| U9 | LM324 | Quad operational amplifier |
| C1–C4 | Ceramic capacitors | Probable bias filtering |

The component assignments are based on physical PCB inspection,
continuity measurements and available component datasheets.

### 3.2 External Prototype Components

The following designators refer to the external ESP32 interface
schematic V0.0.2.

| Reference | Component | Function |
|---|---|---|
| PR1 | 100 kΩ trimmer (W104) | Manual contrast adjustment |
| R2 | 10 kΩ resistor | Series resistance |
| CN1 pin 4 | V0 | Contrast voltage input |
| CN1 pin 20 | VEE | Negative voltage source |
| CN1 pin 2 | GND | Ground reference |

> [!NOTE]
> Component reference designators on the original LCD PCB
> are independent of the external prototype schematic.
>
> For example, the original LCD Q1 is part of the contrast
> control circuit, while the external Q1 is a 2N2222A
> transistor used for hardware reset.

---

## 4. Reconstructed Circuit Architecture

The display incorporates an internally generated negative
voltage supply and a transistor-based control stage.

The external contrast input influences the transistor
through a series resistor.

```mermaid
flowchart TD
    VCC["+5 V Logic Supply"]
    U6["U6 Voltage Inverter"]
    U7["U7 Voltage Inverter"]
    NEG["Raw Negative Supply"]
    INPUT["CN1 Pin 4 V0"]
    CN2["CN2 Pin 4"]
    J3["J3 Lower Pad"]
    R7["R7 2.2 kΩ"]
    Q1["Q1 Probable PNP Stage"]
    R6["R6 0 Ω"]
    DIV["26.8 kΩ Bias Network"]
    LM["U9 LM324"]
    LCD["LCD Driver Circuitry"]

    VCC --> U6
    U6 --> U7
    VCC --> U7
    U7 --> NEG
    NEG --> Q1

    INPUT --- CN2
    INPUT --- J3
    INPUT --> R7
    R7 --> Q1

    Q1 --> R6
    R6 --> DIV
    R6 --> LM

    VCC --> DIV
    VCC --> LM

    DIV --> LM
    LM --> LCD
```

The diagram represents the reconstructed functional architecture.

The complete internal electrical schematic and individual
operational amplifier connections remain under investigation.

An externally accessible negative voltage has been identified
at CN1 pin 20 and successfully used for contrast adjustment.

The exact internal routing between the voltage converters
and CN1 pin 20 remains to be documented.

---

## 5. External Contrast Input

### 5.1 CN1 Pin 4 – V0

CN1 pin 4 was initially identified as a possible contrast
control input based on the connector layout.

Subsequent measurements confirmed its connection to
the transistor-based bias circuitry.

Functional display testing confirmed that varying the negative
voltage applied to this input changes the visible LCD contrast.

### 5.2 Initial Resistance Measurements

The following measurements were performed with the display
disconnected from its power supply.

| Measurement | Result |
|---|---:|
| CN1 pin 4 → CN1 pin 2 | >200 kΩ |
| CN1 pin 4 → CN1 pin 3 | >200 kΩ |
| CN1 pin 4 → U6 pin 5 | >200 kΩ |
| CN1 pin 4 → U7 pin 5 | >200 kΩ |
| CN1 pin 4 → U9 pin 11 | >200 kΩ |

The readings indicate that no low-resistance connection
was detected under the tested measurement conditions.

The presence of semiconductor junctions prevents these
measurements from establishing complete electrical isolation.

### 5.3 Verified Signal Path

| Measurement | Result |
|---|---:|
| CN1 pin 4 → CN2 pin 4 | Continuity |
| CN1 pin 4 → J3 lower pad | Continuity |
| CN1 pin 4 → R7 right terminal | Approximately 0 Ω |
| CN1 pin 4 → R7 left terminal | 2.19 kΩ |
| R7 left terminal → Q1 lower-right terminal | Continuity |

These measurements establish a resistive connection
between the external control input and the probable
transistor base.

### 5.4 Functional Identification

The following electrical functions have been established
through prototype testing.

| Connector | Signal | Function |
|---|---|---|
| CN1.2 | GND | Common voltage reference |
| CN1.3 | VDD | Positive logic supply |
| CN1.4 | V0 | Adjustable contrast input |
| CN1.20 | VEE | Negative voltage output |

A clearly readable display was obtained with V0 adjusted
to approximately −12.4 V relative to GND.

---

## 6. Configuration Jumper J3

J3 is located adjacent to Q1 and R7.

The jumper was found in an open configuration during
the investigation.

### 6.1 Observed Connections

| Connection | Status |
|---|---|
| J3 lower pad → CN1 pin 4 | Confirmed |
| J3 lower pad → R7 right terminal | Confirmed |
| J3 lower pad → J3 upper pad | Open |
| J3 upper pad → R7 | No direct connection identified |
| J3 upper pad → R6 | No direct connection identified |

The original purpose of J3 remains unknown.

Possible functions include:

- Alternative contrast control configuration
- Internal bias configuration
- Production-specific configuration
- Optional temperature compensation

These possibilities remain unverified.

### 6.2 Current Configuration

J3 remains open.

Successful manual contrast adjustment was achieved without
modifying this jumper or any other component on the original
LCD PCB.

> [!WARNING]
> J3 must remain in its original open configuration until
> the electrical function of both jumper terminals has
> been established.

---

## 7. Transistor Identification

### 7.1 Physical Identification

| Parameter | Observation |
|---|---|
| PCB reference | Q1 |
| Package | SOT-23 |
| SMD marking | Y2 |
| Probable type | PNP bipolar transistor |
| Candidate component | SS8550 |
| Exact manufacturer | Unknown |

The Y2 marking is consistent with multiple SMD semiconductor
devices.

The SS8550 is considered a possible identification candidate
based on the package, marking, measured junction characteristics
and surrounding circuitry.

The exact component type has not been conclusively established.

### 7.2 Physical Terminal Assignment

The following orientation applies when viewing the rear PCB
with CN1 positioned at the bottom.

| Physical position | Probable terminal | Electrical connection |
|---|---|---|
| Lower right | Base | R7 |
| Upper right | Emitter | R6 |
| Left | Collector | U7 pin 5 |

The identification of the common base terminal is supported
by semiconductor junction measurements.

Emitter and collector assignments are inferred from
the circuit topology and candidate component datasheet.

---

## 8. Semiconductor Junction Testing

### 8.1 Test Conditions

| Parameter | Configuration |
|---|---|
| Instrument | BENNING MM 3 |
| Measurement mode | Diode test |
| Display power supply | Disconnected |
| Component state | Installed on PCB |
| External control input | Disconnected |

### 8.2 Measurement Results

| Test | Positive probe | Negative probe | Result |
|---:|---|---|---:|
| 1 | Lower right | Upper right | OL |
| 2 | Lower right | Left | OL |
| 3 | Upper right | Lower right | 0.686 V |
| 4 | Left | Lower right | 0.685 V |
| 5 | Left | Upper right | 1.901 V |
| 6 | Upper right | Left | OL |

### 8.3 Interpretation

Two forward-biased semiconductor junctions were observed
with the negative measurement probe connected to
the lower-right terminal.

The measured forward voltages were:

- 0.686 V
- 0.685 V

These values are consistent with silicon PN junctions
and support the identification of a PNP transistor.

The 1.901 V reading between the remaining terminals may
originate from an alternative current path through
the surrounding PCB circuitry.

The transistor was not removed from the PCB during testing.

Consequently, the measurements cannot independently establish
all transistor characteristics or rule out parallel circuit paths.

---

## 9. Control Resistor R7

This section refers to R7 on the original LCD PCB.

### 9.1 Component Characteristics

| Parameter | Value |
|---|---:|
| SMD marking | 222 |
| Nominal resistance | 2.2 kΩ |
| Measured resistance | 2.19 kΩ |
| Difference | −10 Ω |
| Relative deviation | Approximately −0.45% |

The resistance is consistent with the nominal component value.

### 9.2 Functional Interpretation

R7 provides a series resistance between the external
contrast input and the probable transistor base.

Potential functions include:

- Base current limitation
- Control input isolation
- Definition of the external control response

The exact intended external drive characteristics
remain unknown.

---

## 10. Internal Negative Voltage Supply

### 10.1 Voltage Generation

The reconstructed circuit contains two charge-pump
voltage converters.

Initial measurements produced the following results.

| Component | Measurement point | Voltage |
|---|---|---:|
| U6 | Pin 5 | Approximately −5 V |
| U7 | Pin 5 | −14.8 V |
| Q1 | Left terminal | −14.8 V |

The direct connection between U7 pin 5 and the single
terminal of Q1 was verified through continuity measurements.

The positive logic supply and raw negative supply provided
an available potential difference of approximately 19.8 V
during the initial investigation.

This voltage difference must not be interpreted as the rated
LCD operating voltage.

### 10.2 External Negative Voltage Output

Further investigation identified CN1 pin 20 as an
externally accessible negative voltage output.

| Parameter | Result |
|---|---:|
| Connector | CN1 pin 20 |
| Assigned signal name | VEE |
| Unloaded voltage | Approximately −14.2 V |
| Loaded voltage during one test | −13.67 V |
| Reference | CN1 pin 2 |
| Maximum output current | Unknown |

CN1 pin 20 was originally unpopulated.

Access to this connection enabled successful manual
contrast adjustment without an additional external
negative voltage converter.

### 10.3 Observed Supply Characteristics

The magnitude of the negative supply varied between
different operating and loading conditions.

Observed measurements include:

| Measurement point | Voltage |
|---|---:|
| U6 pin 5 | −4.64 V |
| U7 pin 5 during initial testing | −14.80 V |
| U7 pin 5 with external pull-down | −13.80 V |
| CN1 pin 20 unloaded | −14.20 V |
| CN1 pin 20 during loaded testing | −13.67 V |

These measurements were taken during different test sessions.

They must not be interpreted as simultaneous measurements
under identical supply and load conditions.

The output impedance and maximum permissible load
of the negative supply remain uncharacterized.

Further details are documented in the
[Power Supply Analysis](power-supply.md).

---

## 11. LCD Bias Resistor Network

### 11.1 Component Values

The following components are located on the original LCD PCB.

| Reference | Resistance |
|---|---:|
| R1 | 2.2 kΩ |
| R2 | 2.2 kΩ |
| R3 | 18 kΩ |
| R4 | 2.2 kΩ |
| R5 | 2.2 kΩ |
| R6 | 0 Ω |
| Total | 26.8 kΩ |

The calculated and measured total resistance are consistent.

### 11.2 Verified Terminal Connections

| Connection | Status |
|---|---|
| R1 right terminal → +5 V | Confirmed |
| R6 → Q1 probable emitter | Confirmed |
| R6 → U9 pin 11 | Confirmed |
| U9 pin 4 → +5 V | Confirmed |

The resistor network operates between the positive supply
and the controlled potential at R6.

The intermediate voltages are expected to be associated
with the four operational amplifier channels of U9.

### 11.3 Theoretical Divider Ratios

Assuming the reconstructed resistor chain and negligible
intermediate loading, the individual voltage drops are
proportional to the corresponding resistor values.

| Resistor | Resistance | Percentage of total voltage |
|---|---:|---:|
| R1 | 2.2 kΩ | 8.21% |
| R2 | 2.2 kΩ | 8.21% |
| R3 | 18 kΩ | 67.16% |
| R4 | 2.2 kΩ | 8.21% |
| R5 | 2.2 kΩ | 8.21% |

The symmetric resistor arrangement is consistent with
the generation of multiple LCD bias levels.

The individual intermediate voltages at the final
functional contrast setting remain to be measured.

---

## 12. Initial Operating Test

### Test ID: CONTRAST-001

### 12.1 Objective

Determine the operating condition of the bias circuitry
with an externally disconnected contrast input.

### 12.2 Configuration

| Parameter | Configuration |
|---|---|
| Logic supply | +5 V |
| CN1 pin 4 | Floating |
| ESP32 | Disconnected |
| LCD controller initialization | Not performed |
| External contrast potentiometer | Disconnected |

### 12.3 Measurement Results

All measurements were performed relative to CN1 pin 2
unless otherwise specified.

| Measurement point | Voltage |
|---|---:|
| CN1 pin 3 | +5.00 V |
| CN1 pin 4 | +3.40 V |
| Q1 probable base | +3.80 V |
| Q1 probable emitter | +4.85 V |
| Q1 probable collector | −14.80 V |
| R6 | +4.84 to +4.85 V |

The external input also produced an earlier reading
of approximately +3.2 V.

### 12.4 Calculated Bias Network Voltage

$$
V_{BIAS} = V_{CC} - V_{R6}
$$

$$
V_{BIAS} = 5.00\,V - 4.85\,V
$$

$$
V_{BIAS} = 0.15\,V
$$

The resulting voltage difference across the resistor
network is very low.

### 12.5 Observed Measurement Discrepancy

The sequential terminal measurements suggest the following
emitter-to-base voltage.

$$
V_{EB} = V_E - V_B
$$

$$
V_{EB} = 4.85\,V - 3.80\,V
$$

$$
V_{EB} = 1.05\,V
$$

A subsequent direct measurement between the presumed
emitter and base returned approximately −0.99 V.

The measured polarity conflicts with the sequential
node measurements.

Possible explanations include:

- Reversed measurement probe orientation
- Measurement-induced loading
- Changes in the floating control input potential
- Inconsistent probe contact
- Unverified transistor terminal assignment
- Time-dependent circuit behavior

The discrepancy remains unresolved.

The floating-input measurements must therefore be
treated with caution.

### 12.6 Visual Observation

No visible graphical content was observed.

The LCD controller had not been initialized.

The absence of visible content could not establish
whether the LCD panel or controller was operational.

### 12.7 Result

The internal negative supply was operational.

The resistor network exhibited a voltage difference
of approximately 0.15 V under the observed floating-input
condition.

Functional contrast adjustment was not demonstrated
during this test.

---

## 13. Controlled Pull-Down Test

### Test ID: CONTRAST-002

### 13.1 Objective

Determine the response of the contrast control circuit
to a defined external resistive load.

### 13.2 Test Configuration

A 100 kΩ resistor was connected between CN1 pin 4
and CN1 pin 2.

```mermaid
flowchart TD
    GND["CN1 Pin 2 GND"]
    EXT["External 100 kΩ"]
    INPUT["CN1 Pin 4"]
    R7["R7 2.19 kΩ"]
    BASE["Q1 Base"]
    EMITTER["Q1 Emitter"]
    COLLECTOR["Q1 Collector"]
    NEG["U7 Negative Output"]
    DIV["LCD Bias Network"]

    GND --- EXT
    EXT --- INPUT
    INPUT --- R7
    R7 --- BASE
    EMITTER --- DIV
    COLLECTOR --- NEG
```

The diagram identifies the external resistor and
the reconstructed transistor terminal connections.

### 13.3 Measurement Results

| Measurement point | Voltage |
|---|---:|
| CN1 pin 3 | +5.00 V nominal |
| CN1 pin 4 | +0.14 V |
| R7 left terminal / Q1 base | +0.15 V |
| R6 / Q1 emitter | +0.73 V |
| U7 pin 5 | −13.80 V |

### 13.4 Emitter-to-Base Voltage

$$
V_{EB} = V_E - V_B
$$

$$
V_{EB} = 0.73\,V - 0.15\,V
$$

$$
V_{EB} = 0.58\,V
$$

The calculated emitter-to-base voltage is consistent
with a conducting silicon PNP transistor under
low-current conditions.

### 13.5 Bias Network Voltage

$$
V_{BIAS} = 5.00\,V - 0.73\,V
$$

$$
V_{BIAS} = 4.27\,V
$$

The voltage difference across the bias network increased
substantially compared with the floating-input condition.

### 13.6 External Pull-Down Current

$$
I_{EXT} = \frac{0.14\,V}{100000\,\Omega}
$$

$$
I_{EXT} = 1.4\,\mu A
$$

The measured response demonstrates that a relatively
small external current can significantly influence
the bias control stage.

### 13.7 Estimated Divider Current

$$
I_{DIVIDER} = \frac{4.27\,V}{26800\,\Omega}
$$

$$
I_{DIVIDER} \approx 159.33\,\mu A
$$

This calculation assumes negligible loading at
the intermediate resistor nodes.

Additional current consumed by the operational amplifier
and surrounding circuitry is excluded.

### 13.8 Measurement Resolution Considerations

The difference between the recorded CN1 pin 4 voltage
and the transistor base voltage is approximately 10 mV.

The expected voltage drop across R7 at an external current
of 1.4 µA would be approximately 3.1 mV if both components
carried the same current.

The previously recorded voltages do not provide sufficient
resolution to accurately determine the current through R7.

A direct millivolt measurement across R7 is required
for further characterization.

### 13.9 Visual Observation

The display remained visually blank with the LED
backlight operating.

The LCD controller had not been initialized.

No functional graphics test was performed during
this investigation.

### 13.10 Result

The external pull-down resistor produced a measurable
change in the internal bias circuitry.

The electrical influence of CN1 pin 4 was confirmed.

This configuration did not establish a functional
contrast operating point.

---

## 14. Comparison of Initial Operating Conditions

| Parameter | CONTRAST-001 | CONTRAST-002 |
|---|---:|---:|
| External resistor | None | 100 kΩ |
| Input configuration | Floating | Pull-down to GND |
| Logic supply | +5.00 V | +5.00 V nominal |
| Contrast input | +3.40 V | +0.14 V |
| Q1 base | +3.80 V | +0.15 V |
| Q1 emitter | +4.85 V | +0.73 V |
| Negative converter output | −14.80 V | −13.80 V |
| Bias network voltage | 0.15 V | 4.27 V |
| Estimated divider current | 5.60 µA | 159.33 µA |
| Visible graphics | None | None |
| Controller initialized | No | No |

### 14.1 Observed Changes

| Parameter | Change |
|---|---:|
| Contrast input | −3.26 V |
| Q1 emitter | −4.12 V |
| Bias network voltage | +4.12 V |
| Negative supply magnitude | −1.00 V |

The measurements demonstrate a clear electrical response
to the external pull-down configuration.

The complete transfer characteristic remains unverified.

---

## 15. Theoretical Control Behavior

### 15.1 PNP Control Stage

The reconstructed circuit is consistent with a PNP
emitter follower referenced to a negative collector supply.

Under suitable operating conditions, the emitter potential
may approximately follow the base potential with an
additional forward junction voltage.

$$
V_E \approx V_B + V_{EB}
$$

A simplified theoretical model is:

$$
V_{BIAS} \approx V_{CC} - (V_B + V_{EB})
$$

The actual relationship depends on:

- Transistor operating current
- Current gain
- Junction temperature
- External input impedance
- Charge-pump output resistance
- Operational amplifier current consumption
- LCD driver loading

The simplified model has not been validated across
the complete operating range.

### 15.2 Implications for External Control

The initial investigation suggested that decreasing
the transistor base potential would decrease the
emitter potential.

This would increase the voltage difference across
the LCD bias resistor network.

Functional testing subsequently demonstrated that
a sufficiently negative voltage at CN1 pin 4
produces a readable display.

The experimentally observed behavior supports the
original control hypothesis.

The exact internal transfer characteristic remains
to be measured.

---

## 16. LCD Driver Voltage Requirements

The AVANT SDN8080G datasheet lists the following
operating characteristics.

| Parameter | Specification |
|---|---:|
| Logic supply voltage | 2.7–5.5 V |
| LCD bias voltage range | 6–28 V |
| External bias levels | 4 |
| Supported duty cycle | 1/64–1/256 |

The initially calculated resistor network voltage
of 4.27 V was below the listed driver bias supply range.

The actual voltage between the LCD driver supply terminals
has not yet been directly measured at the successful
contrast setting.

### 16.1 Voltage Definition

Three different voltage quantities must be distinguished.

| Voltage | Description |
|---|---|
| VDD | Positive logic supply |
| VEE | Raw negative voltage output |
| V0 | External contrast control voltage |

The potential difference between VDD and V0 can be
calculated using:

$$
\Delta V = V_{DD} - V_0
$$

For an illustrative nominal supply of +5 V and a
contrast input of −12.4 V:

$$
\Delta V = 5.0\,V - (-12.4\,V)
$$

$$
\Delta V = 17.4\,V
$$

This calculation describes the potential difference
between two connector terminals.

The actual LCD bias voltage may differ due to the
internal transistor stage and bias network.

> [!IMPORTANT]
> The maximum permitted operating voltage of an LCD
> driver IC does not establish the maximum permitted
> voltage of the connected LCD glass.
>
> The experimentally determined contrast setting must
> not be interpreted as a guaranteed manufacturer rating.

---

## 17. Possible Original Host Implementation

The original host controller was unavailable during
the investigation.

Several possible external control methods have been considered.

### 17.1 Analog Voltage Control

The original host may have generated an adjustable
analog control voltage using an external analog circuit.

### 17.2 Resistive Control

A variable resistance or switched resistor network
may have controlled the transistor base potential.

Functional testing has demonstrated that a resistive
adjustment circuit can successfully control the display.

The original host implementation remains unknown.

### 17.3 Temperature Compensation

The separate temperature-dependent component indicates
that the original host may have monitored the display
temperature.

The measured resistance of approximately 1.92 kΩ
and positive temperature coefficient are consistent
with a PTC sensor.

The original host may have adjusted the contrast input
according to the measured temperature.

### 17.4 Electronically Controlled Bias

The original system may have used a DAC, filtered PWM
signal or dedicated transistor interface to regulate
the display contrast.

None of these original implementation methods
have been confirmed.

---

## 18. Experimental Contrast Adjustment

### 18.1 Available Experimental Components

| Component | Value | Status |
|---|---:|---|
| Fixed resistor | 100 Ω | Tested |
| Fixed resistor | 5 kΩ | Available |
| Fixed resistor | 10 kΩ | Implemented |
| Fixed resistor | 100 kΩ | Tested |
| Fixed resistor | 1 MΩ | Available |
| Potentiometer | 10 kΩ | Tested |
| Trimmer W104 | 100 kΩ | Implemented |
| ESP32 DevKit V1 | 3.3 V logic | Operational |
| External power supply | 5 V nominal | Operational |

### 18.2 Initial Ground-Referenced Adjustment

Several ground-referenced resistor and potentiometer
configurations were evaluated.

These configurations produced measurable changes
at CN1 pin 4.

However, no readable display content was obtained
using the tested ground-referenced configurations.

The investigation was subsequently extended to
the internally generated negative voltage supply.

### 18.3 Discovery of CN1 Pin 20

CN1 pin 20 was originally unpopulated and its electrical
function was initially unknown.

A voltage measurement relative to CN1 pin 2 revealed
approximately −14.2 V.

This discovery provided an accessible negative voltage
source for the external contrast adjustment circuit.

No additional negative voltage converter was required
for the tested prototype.

---

## 19. Functional Contrast Validation

### 19.1 Test ID: CONTRAST-003

#### Objective

Evaluate negative contrast control voltages after
successful establishment of ESP32 communication.

#### Test Configuration

| Parameter | Configuration |
|---|---|
| Host controller | ESP32 DevKit V1 |
| LCD controller | Toshiba T6963CFG |
| Interface | Bidirectional 8-bit parallel |
| Logic supply | External 5 V nominal |
| Contrast supply | CN1 pin 20 |
| Contrast input | CN1 pin 4 |
| Voltage reference | CN1 pin 2 |
| Controller initialization | Performed |
| RAM write/read test | PASS |
| Test patterns | Text and graphics |

#### Preliminary Measurements

One recorded operating condition produced:

| Measurement point | Voltage |
|---|---:|
| CN1 pin 3 (VDD) | +4.86 V |
| CN1 pin 4 (V0) | −9.70 V |
| CN1 pin 20 (VEE) | −13.67 V |

No readable image was observed at this contrast setting.

The available adjustment range was subsequently increased.

#### Visual Results

| Contrast voltage V0 | Observation |
|---:|---|
| Approximately −9.7 V | No visible image |
| Approximately −10.38 V | No visible test bars |
| Approximately −11.1 V | Faint display content |

The first visible display content was observed at
approximately −11.1 V.

#### Result

The negative contrast control method was confirmed.

Further adjustment was required to obtain a clearly
readable image.

---

### 19.2 Test ID: CONTRAST-004

#### Objective

Establish a functional manual contrast adjustment circuit
for the ESP32-controlled LCD prototype.

#### Final Prototype Configuration

| Parameter | Value |
|---|---|
| Hardware revision | V0.0.2 |
| Firmware revision | V0.0.7 |
| Trimmer | W104 |
| Trimmer resistance | 100 kΩ |
| External series resistance | 10 kΩ |
| Contrast supply | CN1 pin 20 |
| Contrast input | CN1 pin 4 |
| Ground reference | CN1 pin 2 |
| Adjustment method | Manual |
| Functional V0 setting | Approximately −12.4 V |

#### External Circuit Connections

| Component terminal | Connection |
|---|---|
| PR1 upper terminal | GND |
| PR1 wiper | CN1 pin 4 (V0) |
| PR1 lower terminal | R2 |
| R2 remaining terminal | CN1 pin 20 (VEE) |

```mermaid
flowchart TD
    GND["CN1.2 GND"]
    PR1["PR1 100 kΩ W104"]
    R2["R2 10 kΩ"]
    VEE["CN1.20 VEE"]
    V0["CN1.4 V0"]
    BIAS["Internal LCD Bias Circuit"]

    GND --- PR1
    PR1 --- R2
    R2 --- VEE
    PR1 -->|Adjustable wiper| V0
    V0 --> BIAS
```

#### Theoretical Adjustment Range

Ignoring the electrical loading of the contrast input,
the external resistor network has a total resistance of:

$$
R_{TOTAL} = 100\,k\Omega + 10\,k\Omega
$$

$$
R_{TOTAL} = 110\,k\Omega
$$

Using an illustrative unloaded VEE voltage of −14.2 V:

$$
I = \frac{14.2\,V}{110000\,\Omega}
$$

$$
I \approx 129.1\,\mu A
$$

The ideal maximum negative wiper voltage would be:

$$
V_{0,min} = -14.2\,V \times \frac{100}{110}
$$

$$
V_{0,min} \approx -12.91\,V
$$

| Parameter | Ideal calculated value |
|---|---:|
| Total resistance | 110 kΩ |
| Divider current | 129.1 µA |
| Least negative setting | 0 V |
| Most negative setting | −12.91 V |

These calculations assume a constant negative supply,
nominal resistor values and an unloaded wiper.

Actual voltages depend on the negative supply loading,
the transistor control stage and component tolerances.

The calculated adjustment range is not a verified
safe operating range.

#### Functional Results

| Test | Result |
|---|---|
| Hardware reset | PASS |
| Controller initialization | PASS |
| Controller status read | PASS |
| Display memory write/read | PASS |
| Text rendering | PASS |
| Graphics rendering | PASS |
| Visible contrast adjustment | PASS |
| Clearly readable display | PASS |

A clearly readable image was obtained with the external
contrast input adjusted to approximately −12.4 V.

The display remained adjustable using PR1.

#### Result

**PASS — Functional manual contrast adjustment established.**

The tested display module successfully rendered visible
text and graphical content using its internally generated
negative voltage supply.

---

## 20. ESP32 Integration and Future Investigation

### 20.1 Current Implementation

The current prototype uses a manually adjustable
contrast circuit.

The ESP32 controls the digital LCD interface independently
of the analog contrast adjustment circuit.

| Function | Implementation |
|---|---|
| Display initialization | ESP32 |
| Hardware reset | ESP32 through external 2N2222A |
| Display communication | Bidirectional parallel interface |
| Contrast voltage generation | Internal LCD circuitry |
| Contrast adjustment | External 100 kΩ trimmer |
| Electronic contrast control | Not implemented |
| Temperature compensation | Not implemented |

### 20.2 Future Electronic Contrast Control

Potential future control methods include:

- External transistor interface
- DAC with an appropriate analog level-shifting stage
- Filtered PWM with a dedicated analog control circuit
- Digital potentiometer with compatible terminal voltage ratings
- Temperature-dependent closed-loop contrast adjustment

The electronic interface must accommodate the negative
operating voltage of the contrast circuit.

Standard 3.3 V digital potentiometers cannot be assumed
to support these negative terminal voltages.

The final implementation must prevent negative voltages
and excessive positive voltages from reaching the ESP32.

### 20.3 Investigation Progress

#### Phase 1 – Measurement Validation

- [x] Identify the external control input.
- [x] Verify R7 resistance.
- [x] Identify the probable transistor base.
- [x] Verify the internal negative supply.
- [x] Perform a controlled pull-down test.
- [x] Identify the external negative voltage output.
- [ ] Resolve the floating-input measurement discrepancy.
- [ ] Verify transistor terminal assignments.
- [ ] Measure the voltage drop directly across R7.

#### Phase 2 – Bias Circuit Characterization

- [x] Verify the bias resistor network resistance.
- [x] Demonstrate negative contrast adjustment.
- [ ] Measure the voltage across each bias resistor.
- [ ] Measure the four LM324 output voltages.
- [ ] Identify the corresponding LCD driver bias connections.
- [ ] Verify the actual LCD driver supply voltage.
- [ ] Determine the rated panel operating voltage.
- [ ] Characterize the negative supply under controlled loads.

#### Phase 3 – Functional Display Test

- [x] Establish ESP32 communication.
- [x] Perform hardware reset.
- [x] Initialize the Toshiba T6963CFG.
- [x] Verify controller status register access.
- [x] Verify display memory read/write operations.
- [x] Generate known graphical test patterns.
- [x] Verify visible pixel response.
- [x] Verify text rendering.
- [x] Verify graphics rendering.
- [x] Evaluate manual contrast adjustment.
- [x] Establish a readable contrast operating point.

#### Phase 4 – Electronic Contrast Control

- [ ] Establish the permissible control input range.
- [ ] Determine the contrast input impedance.
- [ ] Evaluate temperature-dependent contrast changes.
- [ ] Design an appropriate external electronic interface.
- [ ] Evaluate electronic contrast adjustment.
- [ ] Implement temperature monitoring.
- [ ] Investigate automatic temperature compensation.
- [ ] Perform extended stability testing.

---

## 21. Electrical Precautions

The following precautions apply during further investigation.

- Do not connect CN1 pin 4 directly to an ESP32 GPIO.
- Do not connect CN1 pin 20 directly to an ESP32 GPIO.
- Do not connect CN1 pin 20 directly to ground.
- Do not directly connect the raw negative supply to CN1 pin 4.
- Do not bypass the internal transistor control stage.
- Do not bridge J3 without identifying its complete function.
- Do not increase the logic supply to compensate for insufficient contrast.
- Verify the permissible LCD bias voltage before extending the adjustment range.
- Disconnect all power sources before modifying the circuit.
- Avoid prolonged operation without verified LCD drive timing.
- Monitor the negative supply during experimental loading.
- Verify the contrast voltage after changing the power supply.
- Verify component voltage ratings before implementing electronic control.

> [!WARNING]
> The negative voltage supply remains associated with
> the LCD module whenever its supply circuitry is operating.
>
> The external contrast circuit must be treated as a
> negative-voltage circuit independently of the ESP32
> logic voltage.

---

## 22. Current Conclusions

### 22.1 Confirmed Findings

- The display contains an internal negative voltage generator.
- The raw internal negative output reached approximately −14.8 V.
- CN1 pin 20 provides an externally accessible negative voltage.
- CN1 pin 4 controls the visible LCD contrast.
- CN1 pin 4 is connected to the transistor control stage through R7.
- The main bias resistor network measures 26.8 kΩ.
- A 100 kΩ pull-down resistor changes the bias network voltage.
- The initial bias voltage difference increased from 0.15 V to 4.27 V.
- Ground-referenced adjustment did not produce readable content in the tested configurations.
- Negative contrast adjustment produced visible display content.
- A readable display was obtained at approximately −12.4 V.
- A 100 kΩ trimmer and 10 kΩ series resistor provide functional manual adjustment.
- No additional external negative converter was required.
- The original LCD PCB configuration remained unchanged.
- Text and graphical rendering were successfully demonstrated.

### 22.2 Probable Findings

- Q1 is a PNP transistor.
- Q1 may be an SS8550 or electrically similar device.
- Q1 controls the negative potential of the LCD bias network.
- The LM324 buffers intermediate LCD bias voltages.
- The original host provided external contrast adjustment.

### 22.3 Unverified Parameters

- Exact transistor manufacturer and variant.
- Original host contrast adjustment circuit.
- Exact internal connection between U7 and CN1 pin 20.
- Maximum negative supply output current.
- Complete contrast transfer characteristic.
- Manufacturer-rated panel operating voltage.
- Maximum permissible contrast voltage.
- Temperature-dependent contrast compensation.
- Long-term operating stability.

### 22.4 Investigation Summary

| Test ID | Description | Result |
|---|---|---|
| CONTRAST-001 | Floating contrast input | Electrical baseline established |
| CONTRAST-002 | 100 kΩ pull-down to ground | Electrical response confirmed |
| CONTRAST-003 | Negative voltage adjustment | First visible display content |
| CONTRAST-004 | Final manual adjustment circuit | PASS |

The successful combination of bidirectional controller
communication and negative contrast adjustment established
a functional ESP32-controlled LCD prototype.

The absence of visible display content during earlier
tests could therefore be investigated independently
of the digital communication interface.

The final manual adjustment circuit provides a reference
configuration for further firmware development and
future PCB design.

---

## 23. References

- [Toshiba T6963CFG Datasheet](https://www.ims-refacciones-industriales.com/datasheet/T6963CFG.pdf)
- [AVANT SDN8080G Datasheet](https://www.displayfuture.com/Display/datasheet/controller/SDN8080G.pdf)
- [SS8550 SOT-23 Reference Datasheet](https://www.hornby-electronic.com/data/watermark/main/20240802/ss8550-sot-23.pdf)
- [Texas Instruments LM324 Datasheet](https://www.ti.com/lit/ds/symlink/lm324.pdf)
- [NJU7660A Datasheet](https://www.mouser.com/datasheet/2/294/NJU7660A_E-334573.pdf)
- [NXP KTY81 Temperature Sensor Datasheet](https://www.nxp.com/docs/en/data-sheet/KTY81_SER.pdf)

---

## 24. Related Documentation

- [Hardware Analysis](hardware-analysis.md)
- [Component Identification](component-identification.md)
- [Connector Pinout](pinout.md)
- [Power Supply Analysis](power-supply.md)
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

**Investigation status:** Functional manual contrast adjustment verified.

**Hardware revision:** V0.0.2

**Firmware revision:** V0.0.7

**Validated contrast setting:** Approximately −12.4 V

**Last updated:** 2026-12-31