# Power Supply Analysis

> **Bench update** — [Firmware 0.0.7 wiring and test results](bench-0.0.7.md) supersede earlier proposals and pending status entries below. CN1.20 supplies VEE. /RD uses D4. The prototype passed 16 RAM comparisons and rendered text and graphics.

## 1. Overview

This document describes the reconstruction and electrical characterization of the internal power supply circuitry of the Nely NT-G2401281A-FFSESW-NY graphical LCD module.

The primary objectives of this investigation are:

- Identify the external supply requirements.
- Reconstruct the internal voltage conversion circuitry.
- Verify the negative voltage generation.
- Identify the power distribution between individual components.
- Investigate the LCD bias supply.
- Establish suitable power requirements for ESP32 integration.
- Identify potential electrical limitations.

The original manufacturer-specific circuit schematic was unavailable during the investigation.

All reconstructed connections are based on physical PCB inspection, continuity measurements, component datasheets and measured operating voltages.

## 2. External Power Supply

The display module operates from a positive 5 V logic supply.

A separate external negative voltage generator was not required to reproduce the internal negative supply during bench testing.

### 2.1 Supply Connections

| CN1 Pin | Signal | Function | Voltage |
|---:|---|---|---:|
| 1 | FG | Frame ground | Separate connection |
| 2 | VSS | Logic ground | 0 V |
| 3 | VDD | Logic supply | +5 V |
| 4 | V0 | Contrast control | Variable |

The LED backlight is connected through a separate cable pair and is investigated independently.

### 2.2 Test Equipment

| Equipment | Purpose |
|---|---|
| BENNING MM 3 | Voltage and resistance measurements |
| ELEGOO power supply module | 5 V and 3.3 V supply |
| Breadboard | Temporary power distribution |
| External resistors | Controlled loading |
| Jumper wires | Electrical connections |

The ELEGOO power supply module was verified before connecting the display.

The available module does not provide an adjustable current limit.

## 3. Reconstructed Power Supply Architecture

The display contains two cascaded switched-capacitor voltage converters.

The first converter generates a negative voltage relative to logic ground.

The second converter uses the first converter's negative output as its local reference potential.

This configuration allows the generation of a substantially higher negative voltage from a single positive supply.

```mermaid
flowchart TD
    VCC["External +5 V"]
    GND["Logic Ground 0 V"]
    U6["U6 JRC 7660"]
    NEG5["Approximately -5 V"]
    U7["U7 JRC 7660"]
    NEG15["Approximately -15 V"]
    Q1["Q1 PNP control stage"]
    BIAS["Controlled bias supply"]
    U9["U9 LM324"]
    DIV["Resistor divider network"]
    DRV["LCD driver circuitry"]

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

The diagram represents the reconstructed functional power distribution.

Individual capacitor connections and operational amplifier channels remain subject to further verification.

## 4. Positive Supply Distribution

Continuity measurements identified CN1 pin 3 as the main positive supply connection.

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

CN1 pin 1 is electrically connected to the metal display frame.

| Measurement | Result |
|---|---:|
| CN1 pin 1 → Metal frame | 0.1 Ω |
| CN1 pin 1 → CN1 pin 2 | >200 Ω |

No direct low-resistance connection between frame ground and logic ground was identified.

Frame ground remains disconnected during the initial bench investigation.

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

The NJU7660 family is used as the primary technical reference.

The exact installed component revision remains unconfirmed.

### 5.2 Operating Principle

The 7660 family uses switched-capacitor voltage conversion.

During operation, an internal oscillator controls semiconductor switches that charge and discharge an external capacitor.

The stored charge is transferred to an output capacitor with reversed polarity.

This allows a negative supply voltage to be generated without an external transformer or inductor.

### 5.3 Relevant Pin Assignment

| Pin | Signal | Function |
|---:|---|---|
| 2 | CAP+ | Positive flying capacitor terminal |
| 3 | GND | Local reference potential |
| 4 | CAP− | Negative flying capacitor terminal |
| 5 | VOUT | Inverted voltage output |
| 6 | LV / VR | Low-voltage configuration |
| 7 | OSC | Oscillator connection |
| 8 | V+ | Positive supply |

## 6. First Voltage Converter – U6

### 6.1 Verified Connections

| U6 Pin | Connection |
|---:|---|
| 3 | CN1 pin 2 – Logic ground |
| 5 | U7 pin 3 – Second-stage reference |
| 8 | CN1 pin 3 – Positive supply |

### 6.2 Theoretical Calculation

The first converter operates between logic ground and the positive 5 V supply.

The effective input voltage is:

$$
V_{IN1} = V_{CC} - V_{GND}
$$

$$
V_{IN1} = 5V - 0V = 5V
$$

For an ideal inverting charge pump, the output voltage relative to logic ground is:

$$
V_{OUT1} = -V_{IN1}
$$

$$
V_{OUT1} = -5V
$$

### 6.3 Measurement Results

| Measurement point | Expected | Measured |
|---|---:|---:|
| U6 pin 8 | +5 V | +5 V |
| U6 pin 3 | 0 V | 0 V |
| U6 pin 5 | −5 V | Approximately −5 V |

The measured output is consistent with the expected operation of the first voltage inversion stage.

## 7. Second Voltage Converter – U7

### 7.1 Verified Connections

| U7 Pin | Connection |
|---:|---|
| 3 | U6 pin 5 |
| 5 | Q1 single terminal, probable collector |
| 8 | CN1 pin 3 |

The second converter uses the negative output of U6 as its local reference.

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
    I["Q1 control stage"]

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

Its local reference terminal is connected to approximately −5 V.

The effective voltage difference across the second converter is therefore:

$$
V_{IN2} = V_{CC} - V_{REF2}
$$

$$
V_{IN2} = 5V - (-5V)
$$

$$
V_{IN2} = 10V
$$

### 7.3 Theoretical Output Voltage

The second converter generates an inverted voltage relative to its local reference potential.

$$
V_{OUT2} = V_{REF2} - V_{IN2}
$$

$$
V_{OUT2} = -5V - 10V
$$

$$
V_{OUT2} = -15V
$$

The ideal unloaded output voltage is therefore approximately −15 V relative to the main logic ground.

### 7.4 Measurement Results

| Measurement point | Expected | Measured |
|---|---:|---:|
| U7 pin 8 | +5 V | +5 V |
| U7 pin 3 | −5 V | Approximately −5 V |
| U7 pin 5 | −15 V | −14.8 V |

The difference between the ideal calculated output and the measured output is approximately 0.2 V.

This is consistent with practical conversion losses and circuit loading.

## 8. Voltage Conversion Summary

| Parameter | Theoretical | Measured |
|---|---:|---:|
| External logic supply | +5 V | +5 V |
| First inverter output | −5 V | Approximately −5 V |
| Second inverter output | −15 V | −14.8 V |
| Maximum available rail difference | 20 V | 19.8 V |

The measured rail difference is calculated using the positive supply and the raw negative converter output.

$$
V_{SPAN} = V_{CC} - V_{NEG}
$$

$$
V_{SPAN} = 5V - (-14.8V)
$$

$$
V_{SPAN} = 19.8V
$$

This represents the available potential difference before the contrast control stage.

It does not establish the required or permissible LCD panel operating voltage.

## 9. Converter Operating Limits

The NJU7660A reference component specifies an operating voltage range of approximately 1.5 V to 10 V for negative voltage conversion.

The reconstructed second-stage configuration operates near the upper end of this reference range.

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

No elevated supply voltage tests have been performed.

The calculations illustrate how variations in the external supply voltage affect the second-stage converter.

> [!WARNING]
> The maximum operating voltage of the LCD controller alone does not determine the maximum permissible supply voltage of the complete display module.
>
> Increasing the external supply beyond 5 V could exceed the operating limits of the second voltage converter.
>
> The exact installed converter revision must be confirmed before establishing absolute operating limits.

## 10. Converter Output Under Load

The negative voltage output was measured under two different contrast input conditions.

### 10.1 Measurement Results

| Parameter | Floating contrast input | 100 kΩ pull-down |
|---|---:|---:|
| External supply | +5.0 V | +5.0 V |
| U7 negative output | −14.8 V | −13.8 V |
| CN1 pin 4 | +3.40 V | +0.14 V |
| R6 | +4.85 V | +0.73 V |

### 10.2 Observed Voltage Change

The measured negative converter output changed by approximately 1 V.

$$
\Delta V = -13.8V - (-14.8V)
$$

$$
\Delta V = 1.0V
$$

This change is consistent with increased loading of the negative supply.

Potential contributing factors include:

- Charge-pump output resistance
- Increased current through the bias resistor network
- Operational amplifier supply current
- Capacitor equivalent series resistance
- Voltage conversion losses
- Component aging

The individual contributions have not been independently measured.

The effective output resistance cannot be calculated reliably without measuring the total change in converter output current.

## 11. LCD Bias Supply

The negative voltage generated by U7 is associated with a transistor-based control stage.

### 11.1 Identified Components

| Reference | Component | Function |
|---|---|---|
| Q1 | Probable PNP transistor | Bias control |
| R7 | 2.2 kΩ | Base resistor |
| R6 | 0 Ω | Circuit connection |
| U9 | LM324 | Bias voltage buffering |
| R1–R5 | Resistor network | Voltage division |

### 11.2 Reconstructed Connections

| Source | Destination | Status |
|---|---|---|
| U7 pin 5 | Q1 probable collector | Confirmed |
| CN1 pin 4 | R7 right terminal | Confirmed |
| R7 left terminal | Q1 probable base | Confirmed |
| Q1 probable emitter | R6 | Confirmed |
| R6 | U9 pin 11 | Confirmed |
| R6 | R5 left terminal | Confirmed |
| R1 right terminal | CN1 pin 3 | Confirmed |
| U9 pin 4 | CN1 pin 3 | Confirmed |

The electrical connections have been verified through continuity measurements.

The transistor terminal functions are based on the reconstructed circuit and candidate component identification.

## 12. LCD Bias Voltage Divider

### 12.1 Resistor Configuration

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
R_{TOTAL} = 26800\ \Omega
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
    Q1["Q1 controlled supply"]

    VCC --- R1
    R1 --- R2
    R2 --- R3
    R3 --- R4
    R4 --- R5
    R5 --- R6
    R6 --- Q1
```

The diagram represents the reconstructed resistor chain.

Individual intermediate connections to the LM324 remain subject to verification.

### 12.3 Calculated Bias Network Current

For a nominal 26.8 kΩ resistor network, the theoretical divider current is:

$$
I_{DIVIDER} = \frac{V_{CC}-V_{R6}}{R_{TOTAL}}
$$

#### Floating Contrast Input

$$
I = \frac{5.00-4.85}{26800}
$$

$$
I \approx 5.60\ \mu A
$$

#### 100 kΩ Pull-Down Configuration

$$
I = \frac{5.00-0.73}{26800}
$$

$$
I \approx 159.33\ \mu A
$$

### 12.4 Calculated Operating Points

| Parameter | Floating input | 100 kΩ pull-down |
|---|---:|---:|
| Positive supply | +5.00 V | +5.00 V |
| R6 potential | +4.85 V | +0.73 V |
| Divider voltage difference | 0.15 V | 4.27 V |
| Calculated divider current | 5.60 µA | 159.33 µA |

These values represent estimated resistor divider currents under the assumption of negligible loading at the intermediate nodes.

They do not represent the total current consumption of the display or the negative voltage converter.

## 13. LCD Driver Supply Requirements

The installed AVANT SDN8080G LCD drivers specify the following operating characteristics.

| Parameter | Specification |
|---|---:|
| Logic supply voltage | 2.7–5.5 V |
| LCD bias voltage range | 6–28 V |
| External bias levels | 4 |

The measured bias network voltage difference of 4.27 V is below the specified LCD driver bias range.

However, the actual voltage between the driver supply terminals has not yet been directly verified.

The required operating voltage of the specific LCD glass remains unknown.

The available negative power supply provides sufficient voltage headroom to continue investigating the contrast circuitry.

## 14. Capacitor Network

Several capacitors are associated with the voltage generation and LCD bias circuits.

| Reference | Probable function |
|---|---|
| C1–C4 | LCD bias filtering |
| C5 | Supply filtering |
| C6–C9 | Charge-pump conversion and filtering |

The exact capacitance, polarity, voltage rating and circuit assignment of each capacitor remain subject to further investigation.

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

Further characterization would require suitable capacitance, ESR and oscilloscope measurements.

## 15. ESP32 Power Supply Integration

### 15.1 Development Configuration

The initial development configuration uses separate power sources.

| Device | Power source |
|---|---|
| ESP32 DevKit V1 | MacBook USB-C |
| LCD module | External regulated 5 V |
| LED backlight | External 5 V with current limiting |
| Logic-level converters | External regulated 5 V |

```mermaid
flowchart TD
    MAC["MacBook USB-C"]
    ESP["ESP32 DevKit V1"]
    PSU["External regulated 5 V"]
    LCD["LCD module"]
    BUF["Logic-level converters"]
    RES["Current-limiting resistor"]
    LED["LED backlight"]
    GND["Common logic ground"]

    MAC --> ESP
    PSU --> LCD
    PSU --> BUF
    PSU --> RES
    RES --> LED
    ESP --- GND
    LCD --- GND
    BUF --- GND
    LED --- GND
    PSU --- GND
```

### 15.2 Grounding Requirements

- Connect ESP32 ground to the external supply ground.
- Connect CN1 pin 2 to the common ground.
- Maintain a common reference for digital communication.
- Keep the two positive 5 V supply rails separate.
- Keep the internally generated negative voltage isolated from ESP32 GPIOs.
- Leave frame ground disconnected during initial testing.

### 15.3 Power Sequencing

The final implementation must account for the following conditions:

- ESP32 startup
- Display power-up
- Display hardware reset
- Logic-level converter enable states
- Independent power loss
- USB disconnection
- Unintended current through signal pins
- LCD driver timing during reset and shutdown

Backfeeding through digital signal connections must be prevented.

The Toshiba controller requires a hardware reset following power-up.

The final startup and shutdown sequence remains subject to hardware validation.

## 16. Future Standalone Power Supply

A future standalone implementation may use a shared regulated 5 V power supply for the complete system.

The following parameters must be established before selecting the final supply.

- ESP32 peak current consumption
- LCD logic current consumption
- Negative voltage converter input current
- LED backlight operating current
- Logic-level converter current consumption
- Additional peripheral requirements
- Startup current
- Voltage stability under dynamic load

The final power supply rating will be determined using measured operating conditions and an appropriate design margin.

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
| Bias resistor network | Confirmed |
| Contrast input response | Confirmed |
| Exact converter revision | Pending |
| Converter output current | Pending |
| Negative supply ripple | Pending |
| Actual LCD driver bias voltages | Pending |
| Nominal LCD operating voltage | Pending |
| Total display current consumption | Pending |
| Power sequencing validation | Pending |
| Long-term supply stability | Pending |

## 18. Outstanding Measurements

The following measurements are planned for future investigation.

- [ ] Measure the total display logic current.
- [ ] Measure the voltage across each bias resistor.
- [ ] Measure all four LM324 output voltages.
- [ ] Verify the LCD driver supply terminals.
- [ ] Determine the required contrast voltage.
- [ ] Measure the negative supply under normal display operation.
- [ ] Measure charge-pump output ripple.
- [ ] Measure the actual charge-pump switching frequency.
- [ ] Verify power-up and power-down behavior.
- [ ] Evaluate temperature-dependent voltage variation.
- [ ] Perform extended operating tests.

## 19. References

- [Nisshinbo NJU7660A Product Information](https://www.nisshinbo-microdevices.co.jp/en/products/charge-pump/spec/?product=nju7660a)
- [NJU7660A Datasheet](https://www.mouser.com/datasheet/2/294/NJU7660A_E-334573.pdf)
- [Toshiba T6963CFG Datasheet](https://www.ims-refacciones-industriales.com/datasheet/T6963CFG.pdf)
- [AVANT SDN8080G Datasheet](https://www.displayfuture.com/Display/datasheet/controller/SDN8080G.pdf)
- [Texas Instruments LM324 Datasheet](https://www.ti.com/lit/ds/symlink/lm324.pdf)

Component datasheets are used as technical references.

Exact operating limits must be verified against the installed component variants and the specific LCD module.

## 20. Related Documentation

- [Hardware Analysis](hardware-analysis.md)
- [Component Identification](component-identification.md)
- [Connector Pinout](pinout.md)
- [Contrast Control](contrast-control.md)
- [Backlight Analysis](backlight.md)
- [ESP32 Integration](esp32-integration.md)
- [Test Results](test-results.md)

---

Investigation status: Internal voltage generation verified.

LCD bias characterization and complete power supply validation remain in progress.