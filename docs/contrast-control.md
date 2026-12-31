# LCD Contrast Control Investigation

> **Bench update** — [Firmware 0.0.7 wiring and test results](bench-0.0.7.md) supersede earlier proposals and pending status entries below. CN1.20 supplies VEE. /RD uses D4. The prototype passed 16 RAM comparisons and rendered text and graphics.

## 1. Overview

This document describes the investigation and partial reconstruction of the LCD contrast control circuitry of the Nely NT-G2401281A-FFSESW-NY display module.

The original host controller and manufacturer-specific circuit schematics are unavailable.

The investigation focuses on determining how the externally accessible contrast control input influences the internally generated LCD bias voltages.

The primary objectives are:

- Reconstruct the contrast control signal path.
- Identify the transistor-based control stage.
- Characterize the internal negative voltage supply.
- Determine the relationship between CN1 pin 4 and the LCD bias network.
- Establish the intended external control requirements.
- Determine a suitable contrast adjustment method.
- Evaluate future ESP32-based electronic contrast control.

## 2. Investigation Status

| Investigation | Status |
|---|---|
| External contrast input identified | Confirmed |
| Control resistor identified | Confirmed |
| Transistor junction characteristics | Measured |
| Transistor polarity | Probable PNP |
| Exact transistor identification | Pending |
| Internal negative supply | Confirmed |
| Bias resistor network | Confirmed |
| Contrast input response | Confirmed |
| Original external control circuit | Unknown |
| Required LCD operating voltage | Unknown |
| Functional contrast adjustment | Pending |
| Temperature compensation | Pending |
| ESP32 integration | Pending |

## 3. Identified Components

| Reference | Component | Function |
|---|---|---|
| CN1 pin 4 | External connection | Contrast control input |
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

The component assignments are based on physical PCB inspection, continuity measurements and available component datasheets.

## 4. Reconstructed Circuit Architecture

The display incorporates an internally generated negative voltage supply and a transistor-based control stage.

The external contrast input influences the transistor through a series resistor.

```mermaid
flowchart TD
    VCC["+5 V Logic Supply"]
    U6["U6 Voltage Inverter"]
    U7["U7 Voltage Inverter"]
    NEG["Raw Negative Supply"]
    INPUT["CN1 Pin 4"]
    CN2["CN2 Pin 4"]
    J3["J3 Lower Pad"]
    R7["R7 2.2 kΩ"]
    Q1["Q1 PNP Control Stage"]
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

The complete electrical schematic and individual operational amplifier connections remain under investigation.

## 5. External Contrast Input

### 5.1 CN1 Pin 4

CN1 pin 4 was initially identified as a possible contrast control input based on the connector layout.

Subsequent measurements confirmed its connection to the transistor-based bias circuitry.

### 5.2 Initial Resistance Measurements

The following measurements were performed with the display disconnected from its power supply.

| Measurement | Result |
|---|---:|
| CN1 pin 4 → CN1 pin 2 | >200 kΩ |
| CN1 pin 4 → CN1 pin 3 | >200 kΩ |
| CN1 pin 4 → U6 pin 5 | >200 kΩ |
| CN1 pin 4 → U7 pin 5 | >200 kΩ |
| CN1 pin 4 → U9 pin 11 | >200 kΩ |

The readings indicate that no low-resistance connection was detected under the tested measurement conditions.

The presence of semiconductor junctions prevents these measurements from establishing complete electrical isolation.

### 5.3 Verified Signal Path

| Measurement | Result |
|---|---:|
| CN1 pin 4 → CN2 pin 4 | Continuity |
| CN1 pin 4 → J3 lower pad | Continuity |
| CN1 pin 4 → R7 right terminal | Approximately 0 Ω |
| CN1 pin 4 → R7 left terminal | 2.19 kΩ |
| R7 left terminal → Q1 lower-right terminal | Continuity |

These measurements establish a resistive connection between the external control input and the probable transistor base.

## 6. Configuration Jumper J3

J3 is located adjacent to Q1 and R7.

The jumper was found in an open configuration during the investigation.

### Observed Connections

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

> [!WARNING]
> J3 must remain in its original open configuration until the electrical function of both jumper terminals has been established.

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

The Y2 marking is consistent with multiple SMD semiconductor devices.

The SS8550 is considered a suitable identification candidate based on the package, marking, measured junction characteristics and surrounding circuitry.

The exact component type has not been conclusively established.

### 7.2 Physical Terminal Assignment

The following orientation applies when viewing the rear PCB with CN1 positioned at the bottom.

| Physical position | Probable terminal | Electrical connection |
|---|---|---|
| Lower right | Base | R7 |
| Upper right | Emitter | R6 |
| Left | Collector | U7 pin 5 |

The identification of the common base terminal is supported by semiconductor junction measurements.

Emitter and collector assignments are inferred from the circuit topology and candidate component datasheet.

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

Two forward-biased semiconductor junctions were observed with the negative measurement probe connected to the lower-right terminal.

The measured forward voltages were:

- 0.686 V
- 0.685 V

These values are consistent with silicon PN junctions and support the identification of a PNP transistor.

The 1.901 V reading between the remaining terminals may originate from an alternative current path through the surrounding PCB circuitry.

The transistor was not removed from the PCB during testing.

Consequently, the measurements cannot independently establish all transistor characteristics or rule out parallel circuit paths.

## 9. Control Resistor R7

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

R7 provides a series resistance between the external contrast input and the probable transistor base.

Potential functions include:

- Base current limitation
- Control input isolation
- Definition of the external control response

The exact intended external drive characteristics remain unknown.

## 10. Internal Negative Voltage Supply

The contrast control circuit receives a negative voltage generated by two cascaded charge-pump converters.

| Component | Measurement point | Voltage |
|---|---|---:|
| U6 | Pin 5 | Approximately −5 V |
| U7 | Pin 5 | −14.8 V |
| Q1 | Left terminal | −14.8 V |

The direct connection between U7 pin 5 and the single terminal of Q1 was verified through continuity measurements.

The positive logic supply and raw negative supply provide an available potential difference of approximately 19.8 V.

This voltage difference must not be interpreted as the rated LCD operating voltage.

Further details are documented in the
[Power Supply Analysis](power-supply.md).

## 11. LCD Bias Resistor Network

### 11.1 Component Values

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

The resistor network operates between the positive supply and the controlled potential at R6.

The intermediate voltages are expected to be associated with the four operational amplifier channels of U9.

### 11.3 Theoretical Divider Ratios

Assuming the reconstructed resistor chain and negligible intermediate loading, the individual voltage drops are proportional to the corresponding resistor values.

| Resistor | Resistance | Percentage of total voltage |
|---|---:|---:|
| R1 | 2.2 kΩ | 8.21% |
| R2 | 2.2 kΩ | 8.21% |
| R3 | 18 kΩ | 67.16% |
| R4 | 2.2 kΩ | 8.21% |
| R5 | 2.2 kΩ | 8.21% |

The symmetric resistor arrangement is consistent with the generation of multiple LCD bias levels.

The actual intermediate voltages remain to be measured.

## 12. Initial Operating Test

### Test ID: CONTRAST-001

### 12.1 Objective

Determine the operating condition of the bias circuitry with an externally disconnected contrast input.

### 12.2 Configuration

| Parameter | Configuration |
|---|---|
| Logic supply | +5 V |
| CN1 pin 4 | Floating |
| ESP32 | Disconnected |
| LCD controller initialization | Not performed |
| External contrast potentiometer | Disconnected |

### 12.3 Measurement Results

All measurements were performed relative to CN1 pin 2 unless otherwise specified.

| Measurement point | Voltage |
|---|---:|
| CN1 pin 3 | +5.00 V |
| CN1 pin 4 | +3.40 V |
| Q1 probable base | +3.80 V |
| Q1 probable emitter | +4.85 V |
| Q1 probable collector | −14.80 V |
| R6 | +4.84 to +4.85 V |

The external input also produced an earlier reading of approximately +3.2 V.

### 12.4 Calculated Bias Network Voltage

$$
V_{BIAS} = V_{CC} - V_{R6}
$$

$$
V_{BIAS} = 5.00V - 4.85V
$$

$$
V_{BIAS} = 0.15V
$$

The resulting voltage difference across the resistor network is very low.

### 12.5 Observed Measurement Discrepancy

The sequential terminal measurements suggest the following emitter-to-base voltage.

$$
V_{EB} = V_E - V_B
$$

$$
V_{EB} = 4.85V - 3.80V
$$

$$
V_{EB} = 1.05V
$$

A subsequent direct measurement between the presumed emitter and base returned approximately −0.99 V.

The measured polarity conflicts with the sequential node measurements.

Possible explanations include:

- Reversed measurement probe orientation
- Measurement-induced loading
- Changes in the floating control input potential
- Inconsistent probe contact
- Unverified transistor terminal assignment
- Time-dependent circuit behavior

The discrepancy remains unresolved.

The floating-input measurements must therefore be treated with caution.

### 12.6 Visual Observation

No visible graphical content was observed.

The LCD controller had not been initialized.

The absence of visible content cannot establish whether the LCD panel or controller is operational.

### 12.7 Result

The internal negative supply was operational.

The resistor network exhibited a voltage difference of approximately 0.15 V under the observed floating-input condition.

Functional contrast adjustment was not demonstrated.

## 13. Controlled Pull-Down Test

### Test ID: CONTRAST-002

### 13.1 Objective

Determine the response of the contrast control circuit to a defined external resistive load.

### 13.2 Test Configuration

A 100 kΩ resistor was connected between CN1 pin 4 and CN1 pin 2.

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

The diagram identifies the external resistor and the reconstructed transistor terminal connections.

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
V_{EB} = 0.73V - 0.15V
$$

$$
V_{EB} = 0.58V
$$

The calculated emitter-to-base voltage is consistent with a conducting silicon PNP transistor under low-current conditions.

### 13.5 Bias Network Voltage

$$
V_{BIAS} = 5.00V - 0.73V
$$

$$
V_{BIAS} = 4.27V
$$

The voltage difference across the bias network increased substantially compared with the floating-input condition.

### 13.6 External Pull-Down Current

The current through the external 100 kΩ resistor can be estimated from the measured input voltage.

$$
I_{EXT} = \frac{0.14V}{100000\ \Omega}
$$

$$
I_{EXT} = 1.4\ \mu A
$$

The measured response demonstrates that a relatively small external current can significantly influence the bias control stage.

### 13.7 Estimated Divider Current

$$
I_{DIVIDER} = \frac{4.27V}{26800\ \Omega}
$$

$$
I_{DIVIDER} \approx 159.33\ \mu A
$$

This calculation assumes negligible loading at the intermediate resistor nodes.

Additional current consumed by the operational amplifier and surrounding circuitry is excluded.

### 13.8 Measurement Resolution Considerations

The difference between the recorded CN1 pin 4 voltage and the transistor base voltage is approximately 10 mV.

The expected voltage drop across R7 at an external current of 1.4 µA would be approximately 3.1 mV if both components carried the same current.

The previously recorded voltages do not provide sufficient resolution to accurately determine the current through R7.

A direct millivolt measurement across R7 is required for further characterization.

### 13.9 Visual Observation

The display remained visually blank with the LED backlight operating.

The LCD controller had not been initialized.

No functional graphics test was performed during this investigation.

### 13.10 Result

The external pull-down resistor produced a measurable change in the internal bias circuitry.

The electrical influence of CN1 pin 4 is confirmed.

The required functional contrast setting remains unknown.

## 14. Comparison of Operating Conditions

| Parameter | CONTRAST-001 | CONTRAST-002 |
|---|---:|---:|
| External resistor | None | 100 kΩ |
| Input configuration | Floating | Pull-down to GND |
| Logic supply | +5.00 V | +5.00 V |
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

The measurements demonstrate a clear electrical response to the external pull-down configuration.

The transfer characteristic has not yet been established across the full operating range.

## 15. Theoretical Control Behavior

### 15.1 PNP Control Stage

The reconstructed circuit is consistent with a PNP emitter follower referenced to a negative collector supply.

Under suitable operating conditions, the emitter potential may approximately follow the base potential with an additional forward junction voltage.

$$
V_E \approx V_B + V_{EB}
$$

For a simplified theoretical model:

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

The simplified model has not yet been validated across the intended operating range.

### 15.2 Implications for External Control

If the current circuit interpretation is correct, decreasing the transistor base potential will decrease the emitter potential.

This would increase the voltage difference across the LCD bias resistor network.

The existing measurements support this behavior between the two tested conditions.

A negative external control potential may be required to achieve a substantially larger bias voltage.

This remains a working hypothesis.

The permissible control range must be established before applying additional external voltages.

## 16. LCD Driver Voltage Requirements

The AVANT SDN8080G datasheet specifies the following operating characteristics.

| Parameter | Specification |
|---|---:|
| Logic supply voltage | 2.7–5.5 V |
| LCD bias voltage range | 6–28 V |
| External bias levels | 4 |
| Supported duty cycle | 1/64–1/256 |

The measured resistor network voltage of 4.27 V is below the specified driver bias supply range.

However, the actual voltage between the LCD driver supply terminals has not yet been directly measured.

The original panel operating voltage must be determined independently.

> [!IMPORTANT]
> The maximum permitted operating voltage of an LCD driver IC does not establish the maximum permitted voltage of the connected LCD glass.

## 17. Possible Original Host Implementation

The original host controller was unavailable during the investigation.

Several possible external control methods are being considered.

### 17.1 Analog Voltage Control

The original host may have generated an adjustable analog control voltage using an external analog circuit.

### 17.2 Resistive Control

A variable resistance or switched resistor network may have controlled the transistor base current.

### 17.3 Temperature Compensation

The separate temperature-dependent component indicates that the original host may have monitored the display temperature.

The measured resistance of approximately 1.92 kΩ and positive temperature coefficient are consistent with a PTC sensor.

The original host may have adjusted the contrast input according to the measured temperature.

### 17.4 Electronically Controlled Bias

The original system may have used a DAC, filtered PWM signal or dedicated transistor interface to regulate the display contrast.

None of these implementation methods have been confirmed.

## 18. Available Experimental Components

The following components are available for further investigation.

| Component | Value | Status |
|---|---:|---|
| Fixed resistor | 100 kΩ | Tested |
| Fixed resistor | 1 MΩ | Available |
| Linear potentiometer | 10 kΩ | Verified |
| ESP32 DevKit V1 | 3.3 V logic | Available |
| Regulated power supply | 5 V | Available |

The 10 kΩ potentiometer was verified through resistance measurements between its outer terminals and its movable contact.

The potentiometer has not yet been connected to the contrast input.

## 19. ESP32 Integration Considerations

The ESP32 operates at 3.3 V logic levels.

The display contrast circuit is associated with an internal negative voltage supply of approximately −15 V.

Direct electrical control through an ESP32 GPIO has not been validated.

Potential future control methods include:

- External transistor interface
- DAC with an appropriate analog level-shifting stage
- Filtered PWM with a dedicated analog control circuit
- Suitable digital potentiometer with compatible terminal voltage ratings
- Temperature-dependent closed-loop contrast adjustment

The final implementation must prevent negative voltages and excessive positive voltages from reaching the ESP32.

An external control circuit will be evaluated after the required LCD bias operating conditions have been established.

## 20. Future Investigation Plan

### Phase 1 – Measurement Validation

- [x] Identify the external control input.
- [x] Verify R7 resistance.
- [x] Identify the probable transistor base.
- [x] Verify the internal negative supply.
- [x] Perform a controlled pull-down test.
- [ ] Resolve the floating-input measurement discrepancy.
- [ ] Verify transistor terminal assignments.
- [ ] Measure the voltage drop directly across R7.

### Phase 2 – Bias Circuit Characterization

- [ ] Measure the voltage across each resistor in the bias network.
- [ ] Measure the four LM324 output voltages.
- [ ] Identify the corresponding LCD driver bias connections.
- [ ] Verify the actual LCD driver supply voltage.
- [ ] Determine the required panel operating voltage.
- [ ] Characterize the negative supply under load.

### Phase 3 – Functional Display Test

- [ ] Establish ESP32 communication.
- [ ] Perform hardware reset.
- [ ] Initialize the Toshiba T6963CFG.
- [ ] Generate a known graphical test pattern.
- [ ] Verify visible pixel response.
- [ ] Evaluate contrast adjustment with initialized graphics.

### Phase 4 – Electronic Contrast Control

- [ ] Establish the permissible control input range.
- [ ] Design an appropriate external interface.
- [ ] Evaluate manual contrast adjustment.
- [ ] Evaluate electronic contrast adjustment.
- [ ] Implement temperature monitoring.
- [ ] Investigate automatic temperature compensation.

## 21. Electrical Precautions

The following precautions apply during further investigation.

- Do not connect CN1 pin 4 directly to an ESP32 GPIO.
- Do not directly connect the raw negative supply to CN1 pin 4.
- Do not bypass the transistor control stage.
- Do not bridge J3 without identifying its complete circuit function.
- Do not increase the external logic supply to compensate for insufficient contrast.
- Verify the permissible LCD bias voltage before extending the adjustment range.
- Disconnect the power supply before modifying the circuit.
- Avoid prolonged operation without verified LCD drive timing.
- Monitor the negative supply during experimental loading.

## 22. Current Conclusions

The investigation has established the following findings.

### Confirmed

- The display contains an internal negative voltage generator.
- The raw negative output reaches approximately −14.8 V.
- CN1 pin 4 is connected to the transistor control stage through R7.
- The main bias resistor network measures 26.8 kΩ.
- A 100 kΩ pull-down resistor changes the bias network operating voltage.
- The measured bias voltage difference increases from approximately 0.15 V to 4.27 V.

### Probable

- Q1 is a PNP transistor.
- The transistor is an SS8550 or electrically similar device.
- Q1 controls the negative supply potential of the LCD bias network.
- The LM324 buffers intermediate LCD bias voltages.
- The original host provided external contrast adjustment.

### Unverified

- Exact transistor manufacturer and variant.
- Intended external contrast control circuit.
- Required negative control voltage.
- Nominal LCD operating voltage.
- Temperature-dependent contrast compensation.
- Functional display rendering.

## 23. References

- [Toshiba T6963CFG Datasheet](https://www.ims-refacciones-industriales.com/datasheet/T6963CFG.pdf)
- [AVANT SDN8080G Datasheet](https://www.displayfuture.com/Display/datasheet/controller/SDN8080G.pdf)
- [SS8550 SOT-23 Reference Datasheet](https://www.hornby-electronic.com/data/watermark/main/20240802/ss8550-sot-23.pdf)
- [Texas Instruments LM324 Datasheet](https://www.ti.com/lit/ds/symlink/lm324.pdf)
- [NJU7660A Datasheet](https://www.mouser.com/datasheet/2/294/NJU7660A_E-334573.pdf)
- [NXP KTY81 Temperature Sensor Datasheet](https://www.nxp.com/docs/en/data-sheet/KTY81_SER.pdf)

## 24. Related Documentation

- [Hardware Analysis](hardware-analysis.md)
- [Component Identification](component-identification.md)
- [Connector Pinout](pinout.md)
- [Power Supply Analysis](power-supply.md)
- [Backlight Analysis](backlight.md)
- [Temperature Sensor](temperature-sensor.md)
- [ESP32 Integration](esp32-integration.md)
- [Test Results](test-results.md)

---

Investigation status: Electrical control response confirmed.

Functional contrast adjustment and LCD operating voltage verification remain pending.