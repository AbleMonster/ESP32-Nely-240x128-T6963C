# Power Supply Analysis

## 1. Overview

This document describes the reconstruction, electrical
characterization and functional validation of the power
supply circuitry of the Nely NT-G2401281A-FFSESW-NY
graphical LCD module.

The original manufacturer-specific circuit schematic
was unavailable during the investigation.

All reconstructed connections are based on physical
PCB inspection, continuity measurements, component
datasheets and measured operating voltages.

| Parameter | Value |
|---|---|
| Manufacturer | Nely Tech |
| Display | NT-G2401281A-FFSESW-NY |
| Resolution | 240 × 128 pixels |
| Controller | Toshiba T6963CFG |
| Host controller | ESP32 DevKit V1 |
| External LCD supply | +5 V nominal |
| ESP32 supply | USB-C |
| Hardware revision | V0.0.2 |
| Firmware revision | V0.0.7 |
| Validation date | 2026-12-31 |
| Development stage | Functional breadboard prototype |

### 1.1 Investigation Objectives

- Identify the external supply requirements.
- Reconstruct the internal voltage conversion circuitry.
- Verify negative voltage generation.
- Identify power distribution between individual components.
- Investigate the LCD bias supply.
- Identify the externally accessible negative voltage output.
- Establish functional power requirements for ESP32 integration.
- Evaluate the external backlight supply.
- Identify potential electrical limitations.
- Establish requirements for a future dedicated PCB.

### 1.2 Current Result

The LCD module was successfully operated using an external
nominal 5 V supply and its internally generated negative
voltage supply.

A separate external negative voltage generator was not
required for the tested prototype.

Functional display operation was demonstrated with:

- Bidirectional ESP32 communication
- Hardware reset
- Controller status register access
- Display memory write/read operations
- Text rendering
- Graphics rendering
- Manual contrast adjustment
- External LED backlight operation

---

## 2. External Power Supply

The display module operates from a positive nominal
5 V logic supply.

The internally generated negative voltage is accessible
through CN1 pin 20 and is used by the external contrast
adjustment circuit.

### 2.1 Supply Connections

| CN1 Pin | Signal | Function | Prototype configuration |
|---:|---|---|---|
| 1 | FG | Frame ground | Unconnected |
| 2 | VSS | Logic ground | Common GND |
| 3 | VDD | Logic supply | External +5 V |
| 4 | V0 | Contrast control input | Approximately −12.4 V |
| 18 | FS1 | Font selection | GND |
| 19 | BL_IN | Alternative backlight input | Unconnected |
| 20 | VEE | Negative voltage output | Contrast supply |

The LED backlight is connected through a separate
factory-installed cable pair.

The V0 voltage represents the experimentally determined
contrast setting of the investigated module.

### 2.2 Test Equipment

| Equipment | Purpose |
|---|---|
| BENNING MM 3 | Voltage and resistance measurements |
| ELEGOO power supply module | External 5 V supply |
| ESP32 DevKit V1 | Display communication |
| MacBook Air | ESP32 power and programming |
| Breadboard | Temporary power distribution |
| External resistors | Controlled loading and signal adaptation |
| W104 trimmer | Manual contrast adjustment |
| Jumper wires | Electrical connections |

The ELEGOO power supply module provides selectable
5 V and 3.3 V outputs.

The available module does not provide an adjustable
current limit.

### 2.3 Prototype Supply Configuration

| Supply | Connected components |
|---|---|
| USB-C | ESP32 DevKit V1 |
| External +5 V | LCD logic and backlight |
| ESP32 3.3 V | LCD read control pull-up |
| External 3.3 V | Unused |
| Internal VEE | Contrast adjustment network |
| Common GND | ESP32, LCD and external supply |

The ESP32 VIN pin remains disconnected.

The external 3.3 V supply rail remains unused.

---

## 3. Reconstructed Power Supply Architecture

The display contains two cascaded switched-capacitor
voltage converters.

The first converter generates a negative voltage relative
to logic ground.

The second converter uses the first converter's negative
output as its local reference potential.

This configuration allows the generation of a substantially
higher negative voltage from a single positive supply.

```mermaid
flowchart TD
    VCC["External +5 V"]
    GND["Logic Ground 0 V"]
    U6["U6 JRC 7660"]
    NEG5["Approximately -5 V"]
    U7["U7 JRC 7660"]
    NEG15["Approximately -15 V"]
    Q1["Q1 Probable PNP Control Stage"]
    BIAS["Controlled Bias Supply"]
    U9["U9 LM324"]
    DIV["Resistor Divider Network"]
    DRV["LCD Driver Circuitry"]

    VCC --> U6
    GND --> U6

    U6 --> NEG5

    NEG5 --> U7
    VCC --> U7

    U7 --> NEG15

    NEG15 --> Q1
    Q1 --> BIAS

    BIAS --> U9
    BIAS --> DIV

    VCC --> U9
    VCC --> DIV

    DIV --> U9
    U9 --> DRV
```

The diagram represents the reconstructed functional
power distribution.

Individual capacitor connections and operational
amplifier channels remain subject to further verification.

### 3.1 External Negative Voltage Access

CN1 pin 20 provides access to an internally generated
negative voltage.

This connection was originally unpopulated.

Functional testing demonstrated that the available
negative voltage can be used to adjust the LCD contrast
through an external resistive network.

The exact internal routing between U7 and CN1 pin 20
remains to be documented.

### 3.2 Component Reference Convention

Unless otherwise specified, component designators in
sections 3 through 14 refer to the original LCD PCB.

Component designators in the external ESP32 interface
schematic are independent.

| Designator | Original LCD PCB | External prototype |
|---|---|---|
| Q1 | Probable PNP bias transistor | 2N2222A reset transistor |
| R1 | Bias resistor | Backlight resistor |
| R2 | Bias resistor | Contrast series resistor |
| R6 | Bias supply connection | Read control pull-up |
| R7 | Transistor base resistor | Data bus series resistor |

---

## 4. Positive Supply Distribution

Continuity measurements identified CN1 pin 3 as the
main positive supply connection.

### 4.1 Verified Connections

| Source | Destination | Function | Status |
|---|---|---|---|
| CN1 pin 3 | U11 pin 28 | SRAM supply | Confirmed |
| CN1 pin 3 | U6 pin 8 | First converter supply | Confirmed |
| CN1 pin 3 | U7 pin 8 | Second converter supply | Confirmed |
| CN1 pin 3 | U9 pin 4 | LM324 positive supply | Confirmed |
| CN1 pin 3 | R1 right terminal | Bias divider positive supply | Confirmed |
| CN1 pin 3 | CN2 pin 3 | Alternative connector | Confirmed |

### 4.2 Logic Ground

| Source | Destination | Function | Status |
|---|---|---|---|
| CN1 pin 2 | U11 pin 14 | SRAM ground | Confirmed |
| CN1 pin 2 | U6 pin 3 | First converter reference | Confirmed |
| CN1 pin 2 | U10 pin 8 | FS0 configuration | Confirmed |
| CN1 pin 2 | CN2 pin 2 | Alternative connector | Confirmed |

### 4.3 Frame Ground

CN1 pin 1 is electrically connected to the metal
display frame.

| Measurement | Result |
|---|---:|
| CN1 pin 1 → Metal frame | 0.1 Ω |
| CN1 pin 1 → CN1 pin 2 | >200 Ω |

No direct low-resistance connection between frame
ground and logic ground was identified.

Frame ground remains disconnected in hardware
revision V0.0.2.

The final grounding arrangement for a dedicated PCB
remains to be evaluated.

---

## 5. Negative Voltage Generation

### 5.1 Component Identification

Two identical voltage converter ICs were identified.

| Parameter | U6 | U7 |
|---|---|---|
| Manufacturer marking | JRC | JRC |
| Device marking | 7660 | 7660 |
| Package | 8-pin SMD | 8-pin SMD |
| Function | Voltage inverter | Voltage inverter |
| Configuration | First stage | Second stage |

The NJU7660 family is used as the primary technical
reference.

The exact installed component revision remains unconfirmed.

### 5.2 Operating Principle

The 7660 family uses switched-capacitor voltage conversion.

During operation, an internal oscillator controls
semiconductor switches that charge and discharge
an external capacitor.

The stored charge is transferred to an output capacitor
with reversed polarity.

This allows a negative supply voltage to be generated
without an external transformer or inductor.

### 5.3 Relevant Pin Assignment

| Pin | Signal | Function |
|---:|---|---|
| 2 | CAP+ | Positive flying capacitor terminal |
| 3 | GND | Local reference potential |
| 4 | CAP− | Negative flying capacitor terminal |
| 5 | VOUT | Inverted voltage output |
| 6 | LV / VR | Voltage regulator configuration |
| 7 | OSC | Oscillator connection |
| 8 | V+ | Positive supply |

### 5.4 Measurement Reference

All converter output voltages documented in this
investigation are referenced to CN1 pin 2 unless
otherwise specified.

This distinction is particularly important for U7,
whose local ground terminal operates at a negative
potential relative to the main logic ground.

---

## 6. First Voltage Converter – U6

### 6.1 Verified Connections

| U6 Pin | Connection |
|---:|---|
| 3 | CN1 pin 2 – Logic ground |
| 5 | U7 pin 3 – Second-stage reference |
| 8 | CN1 pin 3 – Positive supply |

### 6.2 Theoretical Calculation

The first converter operates between logic ground
and the positive 5 V supply.

The effective input voltage is:

$$
V_{IN1} = V_{CC} - V_{GND}
$$

$$
V_{IN1} = 5\,V - 0\,V = 5\,V
$$

For an ideal inverting charge pump, the output voltage
relative to logic ground is:

$$
V_{OUT1} = -V_{IN1}
$$

$$
V_{OUT1} = -5\,V
$$

### 6.3 Measurement Results

| Measurement point | Expected | Measured |
|---|---:|---:|
| U6 pin 8 | +5 V | +5 V nominal |
| U6 pin 3 | 0 V | 0 V |
| U6 pin 5 | −5 V | Approximately −5 V |

A subsequent measurement during prototype testing
produced an output voltage of approximately −4.64 V.

The measured output is consistent with the expected
operation of the first voltage inversion stage.

Actual output voltage depends on supply voltage,
converter losses and connected load.

---

## 7. Second Voltage Converter – U7

### 7.1 Verified Connections

| U7 Pin | Connection |
|---:|---|
| 3 | U6 pin 5 |
| 5 | Q1 single terminal, probable collector |
| 8 | CN1 pin 3 |

The second converter uses the negative output
of U6 as its local reference.

```mermaid
flowchart TD
    A["CN1 Pin 3 +5 V"]
    B["CN1 Pin 2 GND"]
    C["U6 Pin 8"]
    D["U6 Pin 3"]
    E["U6 Pin 5 -5 V"]
    F["U7 Pin 8"]
    G["U7 Pin 3 -5 V"]
    H["U7 Pin 5 -15 V"]
    I["Q1 Control Stage"]

    A --> C
    B --> D

    C --> E
    D --> E

    E --> G
    A --> F

    F --> H
    G --> H

    H --> I
```

### 7.2 Effective Input Voltage

The positive supply terminal of U7 is connected to +5 V.

Its local reference terminal is connected to
approximately −5 V.

The effective voltage difference across the second
converter is therefore:

$$
V_{IN2} = V_{CC} - V_{REF2}
$$

$$
V_{IN2} = 5\,V - (-5\,V)
$$

$$
V_{IN2} = 10\,V
$$

### 7.3 Theoretical Output Voltage

The second converter generates an inverted voltage
relative to its local reference potential.

$$
V_{OUT2} = V_{REF2} - V_{IN2}
$$

$$
V_{OUT2} = -5\,V - 10\,V
$$

$$
V_{OUT2} = -15\,V
$$

The ideal unloaded output voltage is approximately
−15 V relative to the main logic ground.

### 7.4 Measurement Results

| Measurement point | Expected | Measured |
|---|---:|---:|
| U7 pin 8 | +5 V | +5 V nominal |
| U7 pin 3 | −5 V | Approximately −5 V |
| U7 pin 5 | −15 V | −14.8 V |

The difference between the ideal calculated output
and the initially measured output is approximately 0.2 V.

This is consistent with practical conversion losses
and circuit loading.

### 7.5 Functional Verification

The internal negative supply was subsequently used
to establish a functional external contrast adjustment
circuit.

Successful visual display operation demonstrates that
the internal negative voltage generation provided
sufficient voltage for the tested configuration.

The maximum available output current remains unknown.

---

## 8. Voltage Conversion Summary

### 8.1 Initial Converter Measurements

| Parameter | Theoretical | Measured |
|---|---:|---:|
| External logic supply | +5 V | +5 V |
| First inverter output | −5 V | Approximately −5 V |
| Second inverter output | −15 V | −14.8 V |
| Available rail difference | 20 V | 19.8 V |

The measured rail difference is calculated using
the positive supply and the raw negative converter output.

$$
V_{SPAN} = V_{CC} - V_{NEG}
$$

$$
V_{SPAN} = 5\,V - (-14.8\,V)
$$

$$
V_{SPAN} = 19.8\,V
$$

This represents the available potential difference
before the contrast control stage.

It does not establish the required or permissible
LCD panel operating voltage.

### 8.2 External Connector Measurements

| Signal | Connector | Observed voltage |
|---|---|---:|
| VSS | CN1.2 | 0 V |
| VDD | CN1.3 | +5 V nominal |
| VEE | CN1.20 | Approximately −14.2 V unloaded |
| VEE | CN1.20 | −13.67 V during one loaded test |
| V0 | CN1.4 | Approximately −12.4 V at readable contrast |

The measurements were obtained during different
test sessions and operating conditions.

They must not be interpreted as simultaneous
measurements.

### 8.3 Voltage Definitions

| Signal | Description |
|---|---|
| VDD | Positive LCD logic supply |
| VSS | Logic ground |
| VEE | Negative voltage output |
| V0 | External contrast control input |
| VBIAS | Internal LCD bias network voltage |

The externally measured contrast voltage V0 and
the internal LCD bias network voltage are different
electrical quantities.

---

## 9. Converter Operating Limits

The NJU7660A reference component specifies an operating
voltage range of 1.5 V to 10 V for negative voltage
conversion.

The reconstructed second-stage configuration operates
near the upper end of this reference range.

### 9.1 Theoretical Supply Dependency

Assuming ideal voltage conversion:

| External supply | U6 output | U7 effective supply | U7 output |
|---:|---:|---:|---:|
| 4.50 V | −4.50 V | 9.00 V | −13.50 V |
| 4.75 V | −4.75 V | 9.50 V | −14.25 V |
| 5.00 V | −5.00 V | 10.00 V | −15.00 V |
| 5.25 V | −5.25 V | 10.50 V | −15.75 V |
| 5.50 V | −5.50 V | 11.00 V | −16.50 V |

These values are theoretical calculations only.

No intentional elevated supply voltage tests have
been performed.

The calculations illustrate how variations in the
external supply voltage affect the second-stage converter.

### 9.2 Simplified Supply Relationship

Under ideal conversion conditions:

$$
V_{OUT1} = -V_{DD}
$$

$$
V_{IN2} = 2 \times V_{DD}
$$

$$
V_{OUT2} = -3 \times V_{DD}
$$

A variation of the positive supply voltage can therefore
produce a larger absolute variation at the negative
converter output.

For example, an ideal reduction of the input supply
from 5.0 V to 4.7 V would change the theoretical
negative output from −15.0 V to −14.1 V.

Actual conversion losses and load-dependent voltage
drops must also be considered.

> [!WARNING]
> The maximum operating voltage of the LCD controller
> alone does not determine the maximum permissible
> supply voltage of the complete display module.
>
> Increasing the external supply beyond 5 V could
> exceed the operating limits of the second converter.
>
> The exact installed converter revision must be
> confirmed before establishing absolute operating limits.

---

## 10. Converter Output Under Load

### 10.1 Initial Measurement Results

The negative voltage output was measured under two
different contrast input conditions.

| Parameter | Floating contrast input | 100 kΩ pull-down |
|---|---:|---:|
| External supply | +5.0 V | +5.0 V nominal |
| U7 negative output | −14.8 V | −13.8 V |
| CN1 pin 4 | +3.40 V | +0.14 V |
| Internal R6 | +4.85 V | +0.73 V |

### 10.2 Observed Voltage Change

The measured negative converter output changed
by approximately 1 V.

$$
\Delta V = -13.8\,V - (-14.8\,V)
$$

$$
\Delta V = 1.0\,V
$$

This change is consistent with increased loading
of the negative supply.

Potential contributing factors include:

- Charge-pump output resistance
- Increased current through the bias resistor network
- Operational amplifier supply current
- Capacitor equivalent series resistance
- Voltage conversion losses
- Component aging

The individual contributions have not been independently
measured.

The effective output resistance cannot be calculated
reliably without measuring the total change in converter
output current.

### 10.3 Loaded Prototype Measurement

The following voltage set was recorded during
negative contrast adjustment testing.

| Measurement point | Voltage |
|---|---:|
| CN1 pin 3 – VDD | +4.86 V |
| CN1 pin 4 – V0 | −9.70 V |
| CN1 pin 20 – VEE | −13.67 V |

The available potential difference between VDD
and VEE was:

$$
V_{SPAN} = 4.86\,V - (-13.67\,V)
$$

$$
V_{SPAN} = 18.53\,V
$$

The potential difference between VDD and V0 was:

$$
\Delta V = 4.86\,V - (-9.70\,V)
$$

$$
\Delta V = 14.56\,V
$$

No readable display content was observed at
this particular contrast setting.

Subsequent adjustment of the external contrast
network produced a clearly readable image.

### 10.4 Observed Supply Voltage Variations

During breadboard testing, several positive supply
voltages were recorded under different conditions.

| Observed VDD | Test context |
|---:|---|
| 5.00 V | Initial electrical characterization |
| 4.86 V | Negative contrast investigation |
| 4.72 V | Alternative breadboard supply |
| 4.67 V | Contrast adjustment testing |
| 4.60 V | Additional prototype testing |
| 4.54 V | Earlier display testing |

These readings were recorded at different times,
with different test configurations.

Potential contributing factors include:

- Breadboard contact resistance
- Jumper wire resistance
- Unstable temporary connections
- Supply regulator voltage drop
- Backlight loading
- Measurement contact variations

The individual causes have not been isolated.

The recorded voltages do not establish the minimum
permissible supply voltage of the display module.

### 10.5 Power-Down Observation

During troubleshooting, a brief visible line was
observed on the display when the external supply
was switched off.

The observation may be associated with the different
discharge characteristics of the logic supply,
negative supply and LCD bias circuitry.

The underlying mechanism has not been verified.

No oscilloscope measurements were performed during
the observed shutdown event.

---

## 11. LCD Bias Supply

The negative voltage generated by U7 is associated
with a transistor-based control stage.

### 11.1 Identified Components

| Reference | Component | Function |
|---|---|---|
| Q1 | Probable PNP transistor | Bias control |
| R7 | 2.2 kΩ | Base resistor |
| R6 | 0 Ω | Circuit connection |
| U9 | LM324 | Probable bias voltage buffering |
| R1–R5 | Resistor network | Voltage division |

### 11.2 Reconstructed Connections

| Source | Destination | Status |
|---|---|---|
| U7 pin 5 | Q1 probable collector | Confirmed connection |
| CN1 pin 4 | R7 right terminal | Confirmed |
| R7 left terminal | Q1 probable base | Confirmed connection |
| Q1 probable emitter | R6 | Confirmed connection |
| R6 | U9 pin 11 | Confirmed |
| R6 | R5 left terminal | Confirmed |
| R1 right terminal | CN1 pin 3 | Confirmed |
| U9 pin 4 | CN1 pin 3 | Confirmed |

The electrical connections have been verified
through continuity measurements.

The transistor terminal functions are based on
the reconstructed circuit and candidate component
identification.

### 11.3 External Contrast Supply

The external contrast adjustment circuit uses
the internally generated negative voltage available
at CN1 pin 20.

| External component | Value | Function |
|---|---:|---|
| PR1 | 100 kΩ | Manual adjustment |
| R2 | 10 kΩ | Series resistance |

| Connection | Destination |
|---|---|
| PR1 upper terminal | GND |
| PR1 wiper | CN1 pin 4 |
| PR1 lower terminal | R2 |
| R2 remaining terminal | CN1 pin 20 |

The following diagram represents the external
prototype circuit.

```mermaid
flowchart TD
    GND["CN1.2 GND"]
    PR1["PR1 100 kΩ W104"]
    R2["R2 10 kΩ"]
    VEE["CN1.20 VEE"]
    V0["CN1.4 V0"]
    BIAS["Internal Bias Control"]

    GND --- PR1
    PR1 --- R2
    R2 --- VEE
    PR1 -->|Wiper| V0
    V0 --> BIAS
```

### 11.4 Functional Contrast Operating Point

| Parameter | Result |
|---|---:|
| Negative supply unloaded | Approximately −14.2 V |
| First faint display content | Approximately −11.1 V |
| Clearly readable display | Approximately −12.4 V |
| Additional negative converter | Not required |

The final contrast voltage was adjusted manually
using PR1.

The actual negative supply voltage and internal
bias network voltage at this final setting have
not yet been recorded simultaneously.

See [Contrast Control](contrast-control.md).

---

## 12. LCD Bias Voltage Divider

### 12.1 Resistor Configuration

The following resistors are located on the original LCD PCB.

| Reference | Resistance |
|---|---:|
| R1 | 2.2 kΩ |
| R2 | 2.2 kΩ |
| R3 | 18 kΩ |
| R4 | 2.2 kΩ |
| R5 | 2.2 kΩ |
| R6 | 0 Ω |

The calculated total resistance is:

$$
R_{TOTAL} = 4 \times 2200 + 18000
$$

$$
R_{TOTAL} = 26800\,\Omega
$$

The measured resistance was 26.8 kΩ.

### 12.2 Voltage Divider Architecture

```mermaid
flowchart TD
    VCC["+5 V"]
    R1["R1 2.2 kΩ"]
    R2["R2 2.2 kΩ"]
    R3["R3 18 kΩ"]
    R4["R4 2.2 kΩ"]
    R5["R5 2.2 kΩ"]
    R6["R6 0 Ω"]
    Q1["Q1 Controlled Supply"]

    VCC --- R1
    R1 --- R2
    R2 --- R3
    R3 --- R4
    R4 --- R5
    R5 --- R6
    R6 --- Q1
```

The diagram represents the reconstructed resistor chain.

Individual intermediate connections to the LM324
remain subject to verification.

### 12.3 Calculated Bias Network Current

For a nominal 26.8 kΩ resistor network, the theoretical
divider current is:

$$
I_{DIVIDER} = \frac{V_{CC}-V_{R6}}{R_{TOTAL}}
$$

#### Floating Contrast Input

$$
I = \frac{5.00-4.85}{26800}
$$

$$
I \approx 5.60\,\mu A
$$

#### 100 kΩ Pull-Down Configuration

$$
I = \frac{5.00-0.73}{26800}
$$

$$
I \approx 159.33\,\mu A
$$

### 12.4 Calculated Operating Points

| Parameter | Floating input | 100 kΩ pull-down |
|---|---:|---:|
| Positive supply | +5.00 V | +5.00 V nominal |
| R6 potential | +4.85 V | +0.73 V |
| Divider voltage difference | 0.15 V | 4.27 V |
| Calculated divider current | 5.60 µA | 159.33 µA |

These values represent estimated resistor divider
currents under the assumption of negligible loading
at the intermediate nodes.

They do not represent the total current consumption
of the display or the negative voltage converter.

### 12.5 External Contrast Divider Current

The external contrast adjustment circuit consists
of a 100 kΩ trimmer and a 10 kΩ series resistor.

Ignoring the electrical loading of the wiper:

$$
R_{EXT} = 100\,k\Omega + 10\,k\Omega
$$

$$
R_{EXT} = 110\,k\Omega
$$

Using an illustrative unloaded voltage of −14.2 V:

$$
I_{EXT} = \frac{14.2\,V}{110000\,\Omega}
$$

$$
I_{EXT} \approx 129.1\,\mu A
$$

This represents an idealized external resistor
network current.

The actual load includes the interaction with
the internal transistor control stage.

---

## 13. LCD Driver Supply Requirements

The AVANT SDN8080G reference datasheet specifies
the following operating characteristics.

| Parameter | Specification |
|---|---:|
| Logic supply voltage | 2.7–5.5 V |
| LCD bias voltage range | 6–28 V |
| External bias levels | 4 |

The initially calculated bias network voltage
difference of 4.27 V was below the specified
LCD driver bias range.

The actual voltage between the driver supply
terminals has not yet been directly verified.

The required operating voltage of the specific
LCD glass remains unknown.

### 13.1 Functional Voltage Availability

The successful display tests demonstrate that
the internally generated negative supply provides
sufficient voltage for the tested module and
manual contrast configuration.

A separate external negative voltage generator
was not required.

### 13.2 Voltage Interpretation

Using the nominal positive supply and experimentally
determined contrast input voltage:

$$
\Delta V = V_{DD} - V_0
$$

$$
\Delta V = 5.0\,V - (-12.4\,V)
$$

$$
\Delta V = 17.4\,V
$$

This is an illustrative connector voltage difference.

The actual LCD driver supply voltage depends on
the internal transistor control stage and bias network.

> [!IMPORTANT]
> The permissible voltage range of an LCD driver IC
> does not establish the permissible operating voltage
> of the connected LCD glass.
>
> The experimentally determined contrast setting
> applies to the investigated module and prototype.

---

## 14. Capacitor Network

Several capacitors are associated with the voltage
generation and LCD bias circuits.

| Reference | Probable function |
|---|---|
| C1–C4 | LCD bias filtering |
| C5 | Supply filtering |
| C6–C9 | Charge-pump conversion and filtering |

The exact capacitance, polarity, voltage rating and
circuit assignment of each capacitor remain subject
to further investigation.

### 14.1 Potential Aging Effects

The PCB carries a 201407A date marking.

Component aging may affect:

- Effective capacitance
- Equivalent series resistance
- Voltage conversion efficiency
- Output ripple
- Transient response
- Available output current

No capacitor failure has been confirmed.

Further characterization would require suitable
capacitance, ESR and oscilloscope measurements.

### 14.2 Current Functional Assessment

The internal voltage converters successfully generated
the negative voltage required for the demonstrated
contrast adjustment circuit.

Functional operation alone does not establish
the remaining service life or electrical condition
of the installed capacitors.

---

## 15. ESP32 Power Supply Integration

### 15.1 Implemented Development Configuration

Hardware revision V0.0.2 uses separate power sources
for the ESP32 and LCD module.

| Device | Power source |
|---|---|
| ESP32 DevKit V1 | MacBook USB-C |
| LCD logic | External nominal 5 V |
| LED backlight | External 5 V through R1 |
| Contrast adjustment | Internal VEE output |
| Read control pull-up | ESP32 3.3 V output |
| Active logic-level converters | None |

```mermaid
flowchart TD
    MAC["MacBook USB-C"]
    ESP["ESP32 DevKit V1"]
    PSU["ELEGOO External 5 V"]
    LCD["Nely LCD Module"]
    RES["R1 10 Ω"]
    LED["LED Backlight"]
    VEE["CN1.20 Negative Output"]
    CONTRAST["PR1 and R2"]
    PULL["R6 10 kΩ"]
    RD["CN1.6 RD"]
    GND["Common Logic Ground"]

    MAC --> ESP

    PSU --> LCD
    PSU --> RES
    RES --> LED

    LCD --> VEE
    VEE --> CONTRAST
    CONTRAST -->|V0| LCD

    ESP -->|3.3 V| PULL
    PULL --> RD

    ESP --- GND
    LCD --- GND
    LED --- GND
    PSU --- GND
    CONTRAST --- GND
```

### 15.2 Grounding Requirements

- Connect ESP32 ground to the external supply ground.
- Connect CN1 pin 2 to the common ground.
- Maintain a common reference for digital communication.
- Keep the two positive 5 V supply rails separate.
- Keep the internally generated negative voltage isolated from ESP32 GPIOs.
- Leave frame ground disconnected in the current prototype.
- Leave ESP32 VIN disconnected when powered through USB-C.

### 15.3 Digital Interface Supply

The originally proposed active logic-level converters
were not installed in hardware revision V0.0.2.

The functional breadboard prototype uses passive
resistor networks and a discrete reset transistor.

| Circuit | Implementation |
|---|---|
| Data bus | 5 kΩ series / 10 kΩ pull-down |
| Write control | 1 kΩ series |
| Read control | 1 kΩ series |
| Read pull-up | 10 kΩ to ESP32 3.3 V |
| Chip enable | 1 kΩ series |
| Command/data | 1 kΩ series |
| Hardware reset | 2N2222A transistor |

The external 3.3 V rail of the ELEGOO supply module
is currently unused.

The ESP32 onboard 3.3 V supply provides the reference
for the read control pull-up.

The passive interface was successfully tested with
the investigated hardware.

### 15.4 Measured Interface Voltages

| Measurement | Result |
|---|---:|
| ESP32 3.3 V rail during GPIO testing | 3.26 V |
| ESP32 GPIO HIGH during output testing | Approximately 3.26 V |
| ESP32 GPIO LOW | Approximately 0 V |
| LCD read signal inactive | 3.25 V |
| LCD read signal active | 0.30 V |
| ESP32 data input HIGH during status read | 3.04 V |
| LCD reset inactive | 4.88 V |
| LCD reset active | 0.04 V |

Measurements were recorded during individual
diagnostic tests.

The measured logic levels demonstrate successful
operation under the tested conditions.

Compliance with worst-case component specifications
remains to be evaluated.

### 15.5 LED Backlight Supply

The LED backlight is supplied independently
through its factory-installed wires.

| Parameter | Configuration |
|---|---|
| Supply voltage | +5 V nominal |
| External resistor | R1 |
| Resistance | 10 Ω |
| LED anode | Red wire |
| LED cathode | Black wire |
| CN1 pin 19 | Unconnected |
| Brightness control | Fixed |

The external resistor is connected between the
positive 5 V supply and the red backlight wire.

The black backlight wire is connected to common ground.

The actual backlight current and resistor power
dissipation require separate verification before
final PCB implementation.

See [Backlight Analysis](backlight.md).

### 15.6 Power Sequencing

The final implementation must account for the
following operating conditions:

- ESP32 startup
- Display power-up
- Display hardware reset
- GPIO initialization
- Data bus direction changes
- Independent power loss
- USB disconnection
- External supply disconnection
- Unintended current through signal pins
- LCD driver timing during reset and shutdown

Backfeeding through digital signal connections
must be prevented.

The Toshiba controller requires a hardware reset
following power-up.

The current reset implementation uses an external
2N2222A transistor controlled by ESP32 D22.

The complete startup and shutdown sequence remains
subject to hardware validation.

> [!WARNING]
> The passive resistor networks do not provide
> galvanic isolation or guaranteed protection
> against all power sequencing conditions.
>
> Avoid operating the interconnected prototype
> with either device unintentionally unpowered.

---

## 16. Future Standalone Power Supply

### 16.1 Development Objective

A future standalone implementation may use a shared
regulated 5 V power supply for the complete system.

The dedicated PCB design should eliminate the
temporary breadboard power distribution.

The internally generated negative voltage supply
is expected to remain part of the original LCD module.

An additional external negative converter is currently
not planned.

### 16.2 Required Current Measurements

The following parameters must be established before
selecting the final supply.

| Parameter | Status |
|---|---|
| ESP32 idle current | Pending |
| ESP32 peak current | Pending |
| ESP32 Wi-Fi operating current | Pending |
| LCD logic current | Pending |
| LCD converter input current | Pending |
| LED backlight current | Pending |
| Complete system current | Pending |
| Startup current | Pending |
| Additional peripheral requirements | Pending |

### 16.3 Power Budget

The total system supply current must account for
all loads connected to the main supply.

For measurements taken at the common 5 V input:

$$
I_{TOTAL} =
I_{ESP32} +
I_{LCD} +
I_{BACKLIGHT} +
I_{AUX}
$$

Where:

- IESP32 includes the ESP32 board regulator input current.
- ILCD includes the internal LCD voltage converters.
- IBACKLIGHT represents the separate LED supply current.
- IAUX represents additional peripheral loads.

Internal converter currents must not be counted twice
when using measured LCD module input current.

The final power supply rating will be determined
using measured peak operating conditions and an
appropriate design margin.

### 16.4 PCB Design Considerations

The future PCB design should evaluate:

- Regulated 5 V input supply
- USB and external supply interaction
- Reverse-current protection
- Input supply protection
- Local decoupling capacitors
- Bulk supply capacitance
- Ground distribution
- Backlight current limiting
- Backlight switching or brightness control
- Negative voltage routing
- Contrast adjustment accessibility
- Test points for VDD, VEE and V0
- ESP32 supply stability during wireless operation
- Digital interface voltage margins
- Connector orientation and mechanical clearance

The final component selection remains pending.

### 16.5 Proposed Measurement Points

| Test point | Signal | Purpose |
|---|---|---|
| TP1 | +5 V | Main supply monitoring |
| TP2 | GND | Measurement reference |
| TP3 | +3.3 V | ESP32 logic supply |
| TP4 | VEE | Negative supply monitoring |
| TP5 | V0 | Contrast adjustment |
| TP6 | RESET_N | Hardware reset verification |
| TP7 | LED_A | Backlight supply monitoring |

These test points are proposed for a future PCB revision.

They are not implemented in the current breadboard schematic.

---

## 17. Verification Status

| Investigation | Status |
|---|---|
| Positive supply identification | Confirmed |
| Logic ground identification | Confirmed |
| Frame ground identification | Confirmed |
| First voltage inverter | Confirmed |
| Second voltage inverter | Confirmed |
| Cascaded converter configuration | Confirmed |
| Internal negative supply | Confirmed |
| External negative output CN1.20 | Confirmed |
| Bias resistor network | Confirmed |
| Contrast input response | Confirmed |
| Manual contrast adjustment | PASS |
| ESP32 USB power operation | PASS |
| External LCD supply operation | PASS |
| Common ground configuration | PASS |
| Backlight operation | PASS |
| Bidirectional communication | PASS |
| Text rendering | PASS |
| Graphics rendering | PASS |
| Exact converter revision | Pending |
| Converter output current | Pending |
| Negative supply ripple | Pending |
| Actual LCD driver bias voltages | Pending |
| Rated LCD operating voltage | Pending |
| Total display current consumption | Pending |
| Power sequencing validation | Pending |
| Long-term supply stability | Pending |
| Dedicated PCB implementation | Pending |

---

## 18. Outstanding Measurements

### 18.1 Completed Investigations

- [x] Identify the positive supply connection.
- [x] Identify logic ground.
- [x] Identify frame ground.
- [x] Verify the first voltage inverter.
- [x] Verify the second voltage inverter.
- [x] Verify the cascaded converter configuration.
- [x] Identify the external negative voltage output.
- [x] Verify contrast control input response.
- [x] Establish a readable contrast operating point.
- [x] Verify ESP32 communication.
- [x] Verify display memory read/write operation.
- [x] Verify functional text rendering.
- [x] Verify functional graphics rendering.
- [x] Verify external backlight operation.

### 18.2 Remaining Electrical Measurements

- [ ] Measure the total display logic current.
- [ ] Measure the backlight current in the final configuration.
- [x] Record the initial voltage drop across the 10 Ω backlight resistor (0.610 V).
- [x] Calculate initial resistor power dissipation (37.21 mW).
- [ ] Measure the voltage across each internal bias resistor.
- [ ] Measure all four LM324 output voltages.
- [ ] Verify the LCD driver supply terminals.
- [ ] Record VDD, VEE and V0 at the final contrast setting.
- [ ] Characterize the negative supply under normal operation.
- [ ] Measure charge-pump output ripple.
- [ ] Measure the charge-pump switching frequency.
- [ ] Verify power-up and power-down behavior.
- [ ] Verify independent supply shutdown behavior.
- [ ] Evaluate temperature-dependent voltage variation.
- [ ] Perform extended operating tests.

### 18.3 Future PCB Validation

- [ ] Establish the complete system power budget.
- [ ] Select the final regulated power supply.
- [ ] Verify USB and external power interaction.
- [ ] Evaluate reverse-current protection.
- [ ] Verify digital logic voltage margins.
- [ ] Verify decoupling requirements.
- [ ] Validate supply stability during Wi-Fi operation.
- [ ] Perform thermal measurements.
- [ ] Perform long-term reliability testing.

---

## 19. References

- [Nisshinbo NJU7660A Product Information](https://www.nisshinbo-microdevices.co.jp/en/products/charge-pump/spec/?product=nju7660a)
- [Nisshinbo NJU7660A Datasheet](https://www.nisshinbo-microdevices.co.jp/en/pdf/datasheet/NJU7660A_E.pdf)
- [Toshiba T6963CFG Datasheet](https://www.ims-refacciones-industriales.com/datasheet/T6963CFG.pdf)
- [AVANT SDN8080G Datasheet](https://www.displayfuture.com/Display/datasheet/controller/SDN8080G.pdf)
- [Texas Instruments LM324 Datasheet](https://www.ti.com/lit/ds/symlink/lm324.pdf)

Component datasheets are used as technical references.

Exact operating limits must be verified against the
installed component variants and the specific LCD module.

---

## 20. Related Documentation

- [Hardware Analysis](hardware-analysis.md)
- [Component Identification](component-identification.md)
- [Connector Pinout](pinout.md)
- [Contrast Control](contrast-control.md)
- [Backlight Analysis](backlight.md)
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

**Investigation status:** Functional prototype power supply verified.

**Hardware revision:** V0.0.2

**Firmware revision:** V0.0.7

**External LCD supply:** +5 V nominal

**Negative voltage generation:** Internal

**Validated contrast setting:** Approximately −12.4 V

**Last updated:** 2026-12-31