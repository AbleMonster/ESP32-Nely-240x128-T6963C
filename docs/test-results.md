# Test Results and Investigation Log

> **Bench update** — [Firmware 0.0.7 wiring and test results](bench-0.0.7.md) supersede earlier proposals and pending status entries below. CN1.20 supplies VEE. /RD uses D4. The prototype passed 16 RAM comparisons and rendered text and graphics.

## 1. Overview

This document provides a consolidated record of the hardware investigation,
electrical measurements and functional verification of the Nely
NT-G2401281A-FFSESW-NY graphical LCD module.

The investigation started on 26 December 2026.

All recorded results are based on the physical hardware sample available
during the project.

The original host controller and manufacturer-specific electrical
schematics were unavailable.

This document will be updated as additional hardware and firmware
tests are performed.

> [!IMPORTANT]
> Electrical verification of individual circuits does not establish
> complete functional operation of the LCD module.
>
> Controller communication, graphical output and continuous operation
> remain subject to separate verification.

## 2. Device Under Test

| Parameter | Specification |
|---|---|
| Device identifier | DUT-001 |
| Manufacturer | Nely Tech |
| Model | NT-G2401281A-FFSESW-NY |
| Date marking | 201407A |
| LCD controller | Toshiba T6963CFG |
| Display resolution | 240 × 128 pixels |
| SRAM | Lyontek LY62256SL-70LL |
| Interface | 8-bit parallel |
| Logic supply | 5 V |
| Backlight type | White LED |
| Backlight connection | Separate A/K cable |
| Alternative backlight supply | CN1 pin 19 |
| Original host controller | Unavailable |
| Target platform | ESP32 DevKit V1 |

## 3. Test Equipment

| Equipment ID | Equipment | Purpose |
|---|---|---|
| EQ-001 | BENNING MM 3 | Voltage and resistance measurements |
| EQ-002 | BENNING DUSPOL Digital | Preliminary continuity testing |
| EQ-003 | ELEGOO power supply module | External power supply |
| EQ-004 | Breadboard | Experimental circuits |
| EQ-005 | External resistor assortment | Current limiting and bias testing |
| EQ-006 | 10 kΩ potentiometer | Experimental control circuit |
| EQ-007 | ESP32 DevKit V1 | Future controller integration |
| EQ-008 | Apple MacBook Air | Firmware development |
| EQ-009 | Smartphone camera | Photographic documentation |
| EQ-010 | Temporary jumper wires and laboratory leads | Electrical interconnections |

### 3.1 Measurement Limitations

The initial hardware investigation was performed using a temporary
breadboard assembly and general-purpose measurement equipment.

The following limitations apply:

- Contact resistance within temporary connections.
- Unknown tolerance of external resistors.
- Sequential voltage measurements.
- Limited measurement resolution at low voltages.
- No calibrated luminance measurement.
- No direct LED current measurement using an ammeter.
- No simultaneous multi-channel voltage acquisition.
- No verified manufacturer-specific backlight specifications.
- No controlled thermal test environment.

Calculated values must be interpreted within these limitations.

## 4. Test Result Classification

| Status | Description |
|---|---|
| PASS | Defined test objective successfully verified |
| FAIL | Defined acceptance criteria were not met |
| PARTIAL | Test produced useful results but additional verification is required |
| OBSERVATION | Recorded behavior without a final acceptance decision |
| INCONCLUSIVE | Available evidence is insufficient or contradictory |
| PENDING | Test has not yet been performed |
| BLOCKED | Test cannot proceed until a dependency is resolved |

A PASS classification applies exclusively to the documented test objective.

It does not establish manufacturer compliance, electrical suitability
for permanent operation or long-term reliability.

## 5. Evidence Classification

| Classification | Description |
|---|---|
| MEASURED | Direct physical measurement |
| OBSERVED | Visual or functional observation |
| CALCULATED | Mathematically derived from measured or stated values |
| DOCUMENTED | Manufacturer component specification |
| INFERRED | Technical interpretation supported by available evidence |
| HYPOTHESIS | Proposed explanation requiring verification |

### 5.1 Current Measurement Classification

The following methods are distinguished throughout the investigation.

| Method | Description |
|---|---|
| Direct current measurement | Current measured using an ammeter |
| Resistor voltage calculation | Current calculated from the measured voltage across a known resistor |
| Supply voltage calculation | Current estimated from supply voltage, load voltage and nominal resistance |
| Theoretical calculation | Current calculated using assumed operating conditions |

Current values derived from resistor voltage measurements remain
subject to resistor tolerance and measurement uncertainty.

## 6. Test Identification Convention

The following identifiers are used throughout the repository.

| Prefix | Investigation category |
|---|---|
| HW | Hardware identification |
| CON | Connector and continuity verification |
| PSU | Power supply investigation |
| BIAS | LCD bias resistor network |
| CONTRAST | Contrast control investigation |
| BACKLIGHT | LED backlight investigation |
| TEMP | Temperature sensor investigation |
| ESP | ESP32 hardware verification |
| FW | Firmware verification |
| LCD | Display communication and rendering |
| STAB | Stability and endurance testing |

Test identifiers remain unique throughout the project.

Repeated tests should retain the original test identifier and include
an additional run number or revision where appropriate.

---

## 7. Hardware Identification

### HW-001 – Display Identification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** OBSERVED

#### Objective

Identify the recovered LCD module through physical inspection.

#### Results

| Parameter | Observation |
|---|---|
| Manufacturer | Nely Tech |
| Model | NT-G2401281A-FFSESW-NY |
| Date marking | 201407A |
| Display type | Monochrome graphical LCD |
| Main connector | CN1 |
| Secondary connector footprint | CN2 |
| Populated connector contacts | 18 |
| Available CN1 PCB positions | 20 |
| Additional cable pairs | 2 |

#### Conclusion

The display module was successfully identified using the original
PCB identification label.

---

### HW-002 – Integrated Circuit Identification

**Date:** 2026-12-26<br>
**Status:** PARTIAL<br>
**Evidence:** OBSERVED / DOCUMENTED

#### Objective

Identify the major electronic components installed on the PCB.

#### Results

| Reference | Component | Identification status |
|---|---|---|
| U1–U5 | AVANT SDN8080G | Identified |
| U6 | JRC 7660 | Family identified |
| U7 | JRC 7660 | Family identified |
| U9 | LM324 | Identified |
| U10 | Toshiba T6963CFG | Identified |
| U11 | Lyontek LY62256SL-70LL | Identified |
| Q1 | Y2 marking | Probable SS8550 |
| X1 | 6.00M | Marking identified |

#### Conclusion

The major functional components were identified.

The exact transistor variant and voltage converter revisions
remain unconfirmed.

---

### HW-003 – Oscillator Marking Investigation

**Date:** 2026-12-26<br>
**Status:** OBSERVATION<br>
**Evidence:** OBSERVED / DOCUMENTED / CALCULATED

#### Results

| Parameter | Value |
|---|---:|
| Frequency reference marking | 6.00M |
| Indicated nominal frequency | 6.00 MHz |
| Published controller maximum used for comparison | 5.50 MHz |
| Calculated difference | 0.50 MHz |
| Relative difference | 9.09% |

#### Conclusion

The installed frequency reference carries a marking above the maximum
oscillator frequency stated in the controller documentation used
during the initial investigation.

The actual operating frequency has not been measured.

No modification has been performed.

#### Follow-up

- Measure the operating frequency.
- Verify the oscillator circuit.
- Confirm the applicable controller datasheet revision.
- Investigate potential timing implications.

---

## 8. Connector and Continuity Verification

### CON-001 – Logic Ground Identification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Equipment:** EQ-001<br>
**Evidence:** MEASURED

#### Measurement

| Source | Destination | Resistance |
|---|---|---:|
| U11 pin 14 | CN1 pin 2 | 0.1 Ω |

#### Conclusion

CN1 pin 2 is connected to logic ground.

---

### CON-002 – Positive Supply Identification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Equipment:** EQ-001<br>
**Evidence:** MEASURED

#### Measurement

| Source | Destination | Resistance |
|---|---|---:|
| U11 pin 28 | CN1 pin 3 | 0.1 Ω |

#### Conclusion

CN1 pin 3 is connected to the positive logic supply.

---

### CON-003 – Frame Ground Identification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED

#### Measurements

| Source | Destination | Resistance |
|---|---|---:|
| CN1 pin 1 | Metal frame | 0.1 Ω |
| CN1 pin 1 | CN1 pin 2 | >200 Ω |
| CN1 pin 2 | CN1 pin 3 | >200 Ω |

#### Conclusion

CN1 pin 1 is connected to the metal display frame.

No direct low-resistance connection between frame ground and
logic ground was identified.

No low-resistance short circuit between the positive supply
and ground was detected.

---

### CON-004 – Control Signal Verification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED

#### Measurements

| CN1 Pin | Signal | U10 Pin | Result |
|---:|---|---:|---|
| 5 | /WR | 18 | 0.1 Ω |
| 6 | /RD | 19 | 0.1 Ω |
| 7 | /CE | 20 | Continuity confirmed |
| 8 | C/D | 21 | Continuity confirmed |
| 9 | /RESET | 2 | 0.2 Ω |

#### Conclusion

The control signal assignments were verified through continuity
measurements at the controller terminals and associated PCB vias.

Functional communication remains pending.

---

### CON-005 – Parallel Data Bus Verification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED

#### Measurements

| CN1 Pin | Signal | U10 Pin | Result |
|---:|---|---:|---|
| 10 | D0 | 10 | Continuity confirmed |
| 11 | D1 | 11 | Continuity confirmed |
| 12 | D2 | 12 | Continuity confirmed |
| 13 | D3 | 13 | Continuity confirmed |
| 14 | D4 | 14 | Continuity confirmed |
| 15 | D5 | 15 | Continuity confirmed |
| 16 | D6 | 16 | Continuity confirmed |
| 17 | D7 | 17 | Continuity confirmed |

#### Conclusion

All eight parallel data lines were successfully traced.

No deviation from the reconstructed data bus order was identified.

---

### CON-006 – Font Selection Verification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED / DOCUMENTED

#### Measurements

| Signal | Controller pin | Connection |
|---|---:|---|
| FS0 | U10 pin 8 | Logic ground |
| FS1 | U10 pin 9 | CN1 pin 18 |

#### Resulting Configuration

| CN1 Pin 18 | Character format |
|---|---|
| LOW | 8 × 8 |
| HIGH | 6 × 8 |

#### Conclusion

The external font selection input was identified.

The intended initial operating mode is 8 × 8.

Functional verification of the selected character format remains pending.

---

### CON-007 – Secondary Connector Verification

**Date:** 2026-12-26<br>
**Status:** PARTIAL<br>
**Evidence:** MEASURED

#### Measurements

| CN1 | CN2 | Result |
|---:|---:|---|
| Pin 2 | Pin 2 | Continuity confirmed |
| Pin 3 | Pin 3 | Continuity confirmed |
| Pin 4 | Pin 4 | Continuity confirmed |

#### Conclusion

Partial electrical equivalence between CN1 and CN2 has been verified.

The remaining connections have not been individually tested.

---

## 9. Power Supply Investigation

### PSU-001 – External Supply Verification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Equipment:** EQ-001, EQ-003<br>
**Evidence:** MEASURED

#### Measurements

| Output | Observed voltage |
|---|---:|
| 3.3 V output | Approximately 3.3 V |
| 5 V output | Approximately 5 V |

#### Conclusion

Both output voltages were available for experimental testing.

Supply ripple, transient response and current capability
remain uncharacterized.

---

### PSU-002 – Voltage Converter Connectivity

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED

#### Measurements

| Source | Destination | Result |
|---|---|---|
| U6 pin 8 | CN1 pin 3 | Continuity |
| U6 pin 3 | CN1 pin 2 | Continuity |
| U7 pin 8 | CN1 pin 3 | Continuity |
| U7 pin 3 | U6 pin 5 | Continuity |
| U7 pin 5 | Q1 single terminal | Continuity |

#### Conclusion

The physical connections are consistent with a cascaded negative
voltage converter configuration.

---

### PSU-003 – Negative Voltage Generation

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED / CALCULATED

#### Objective

Verify the operation of both internal voltage inverters.

#### Measurement Results

| Measurement point | Expected | Measured |
|---|---:|---:|
| CN1 pin 3 | +5 V | Approximately +5 V |
| U6 pin 5 | −5 V | Approximately −5 V |
| U7 pin 5 | −15 V | −14.8 V |

#### Calculated Results

| Parameter | Value |
|---|---:|
| First-stage effective input | Approximately 5 V |
| Second-stage effective input | Approximately 10 V |
| Maximum measured rail difference | Approximately 19.8 V |

#### Conclusion

Both internal voltage converters demonstrated the expected
negative voltage generation.

An additional external negative voltage generator was unnecessary
for this test.

---

### PSU-004 – Converter Response Under Load

**Date:** 2026-12-26<br>
**Status:** OBSERVATION<br>
**Evidence:** MEASURED

#### Measurements

| Contrast configuration | U7 output |
|---|---:|
| Floating input | −14.8 V |
| 100 kΩ pull-down | −13.8 V |

#### Conclusion

The magnitude of the negative supply decreased by approximately
1 V after changing the contrast input configuration.

The total converter output current was not measured.

The cause of the voltage change requires additional characterization.

---

## 10. LCD Bias Network

### BIAS-001 – Resistor Identification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** OBSERVED / MEASURED / CALCULATED

#### Results

| Component | Marking | Nominal resistance |
|---|---|---:|
| R1 | 222 | 2.2 kΩ |
| R2 | 222 | 2.2 kΩ |
| R3 | 183 | 18 kΩ |
| R4 | 222 | 2.2 kΩ |
| R5 | 222 | 2.2 kΩ |
| R6 | 0 | 0 Ω |
| R7 | 222 | 2.2 kΩ |

#### Resistance Measurements

| Measurement | Result |
|---|---:|
| Main resistor chain R1–R6 | 26.8 kΩ |
| R7 | 2.19 kΩ |

#### Conclusion

The measured total resistance matches the calculated nominal
resistance of the main bias resistor network.

---

### BIAS-002 – Operational Amplifier Supply Verification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED

#### Measurements

| Source | Destination | Result |
|---|---|---|
| U9 pin 4 | CN1 pin 3 | Continuity |
| U9 pin 11 | R6 | Continuity |
| R1 right terminal | CN1 pin 3 | Continuity |
| R6 | Q1 upper-right terminal | Continuity |

#### Conclusion

The positive supply and controlled lower supply connections
of the LM324 were identified.

Individual amplifier channel connections and output voltages
remain pending.

---

### BIAS-003 – Transistor Junction Verification

**Date:** 2026-12-26<br>
**Status:** PARTIAL<br>
**Equipment:** EQ-001<br>
**Evidence:** MEASURED / INFERRED

#### Test Conditions

- Display disconnected from power supply.
- Multimeter configured for diode testing.
- Q1 installed on the PCB.
- External control input disconnected.

#### Measurement Results

| Positive probe | Negative probe | Reading |
|---|---|---:|
| Lower right | Upper right | OL |
| Lower right | Left | OL |
| Upper right | Lower right | 0.686 V |
| Left | Lower right | 0.685 V |
| Left | Upper right | 1.901 V |
| Upper right | Left | OL |

#### Conclusion

The two measured junction voltages support the hypothesis
that Q1 is a PNP transistor.

The Y2 package marking is consistent with an SS8550 candidate.

Exact transistor identification remains pending.

---

## 11. Contrast Control Investigation

### CONTRAST-001 – Floating Input Test

**Date:** 2026-12-26<br>
**Status:** INCONCLUSIVE<br>
**Evidence:** MEASURED / CALCULATED

#### Test Configuration

| Parameter | Configuration |
|---|---|
| Logic supply | 5 V |
| CN1 pin 4 | Floating |
| ESP32 | Disconnected |
| Controller initialization | Not performed |

#### Measurements

| Measurement point | Voltage |
|---|---:|
| CN1 pin 4 | +3.2 to +3.4 V |
| Q1 probable base | +3.80 V |
| Q1 probable emitter | +4.85 V |
| Q1 probable collector | −14.80 V |
| R6 | +4.84 to +4.85 V |

#### Calculated Results

| Parameter | Value |
|---|---:|
| Bias resistor network voltage | Approximately 0.15 V |
| Estimated divider current | Approximately 5.60 µA |

#### Measurement Discrepancy

The sequential voltage measurements indicate an emitter-to-base
voltage of approximately +1.05 V.

A direct measurement returned approximately −0.99 V.

The original probe orientation requires verification before
interpreting the polarity discrepancy.

#### Conclusion

The negative supply was operational.

The externally floating contrast input did not establish
a verified LCD operating condition.

---

### CONTRAST-002 – External 100 kΩ Pull-Down

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED / CALCULATED

#### Objective

Determine whether an external resistor connected between CN1 pin 4
and logic ground affects the internal bias circuitry.

#### Test Configuration

| Parameter | Configuration |
|---|---|
| External resistor | 100 kΩ |
| Connection | CN1 pin 4 to CN1 pin 2 |
| Logic supply | 5 V nominal |
| Controller initialization | Not performed |

#### Measurement Results

| Measurement point | Voltage |
|---|---:|
| CN1 pin 4 | +0.14 V |
| R7 left terminal | +0.15 V |
| R6 | +0.73 V |
| U7 pin 5 | −13.80 V |

#### Calculated Results

| Parameter | Value |
|---|---:|
| Emitter-to-base voltage | 0.58 V |
| Bias resistor network voltage | 4.27 V |
| External resistor current | 1.40 µA |
| Estimated divider current | 159.33 µA |

#### Observed Behavior

- The bias network voltage increased.
- The negative converter output magnitude decreased.
- The display remained visually blank.
- The LCD controller was not initialized.

#### Conclusion

The external contrast input influences the internal bias circuitry.

The scope of this successful test is limited to the electrical response.

Functional contrast adjustment remains unverified.

---

## 12. LED Backlight Investigation

Detailed electrical analysis, circuit reconstruction and power
calculations are documented in [Backlight Analysis](backlight.md).

### BACKLIGHT-001 – Onboard Resistor Network

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Equipment:** EQ-001, EQ-003, EQ-004, EQ-005<br>
**Evidence:** MEASURED / OBSERVED / CALCULATED / INFERRED

#### Objective

Identify the onboard backlight resistor network and determine
whether it provides current limitation during operation through
the original external backlight cable.

#### Component Identification

| Parameter | R17 | R18 |
|---|---|---|
| Component marking | 150 | 150 |
| Nominal resistance | 15 Ω | 15 Ω |
| Approximate length | 3.0 mm | 3.0 mm |
| Approximate width | 1.6 mm | 1.6 mm |
| Probable package | 1206 | 1206 |
| Actual power rating | Unknown | Unknown |

The physical package dimensions were added during the subsequent
backlight investigation.

#### Resistance Measurements

| Measurement | Result |
|---|---:|
| R17 left → A | 7.5 Ω |
| R17 right → A | 0.1 Ω |
| R18 left → A | 7.5 Ω |
| R18 right → A | 0.1 Ω |
| CN1 pin 19 → A | 7.7 Ω |
| CN1 pin 19 → K | >200 Ω |
| CN1 pin 20 → K | >200 Ω |

#### Equivalent Resistance

$$
R_{EQ} = \frac{15 \times 15}{15+15}
$$

$$
R_{EQ} = 7.5\ \Omega
$$

#### Operating Measurements

| Parameter | Result |
|---|---:|
| Nominal supply voltage | 5 V |
| External resistance | 100 Ω |
| LED forward voltage | 2.84 V |
| Voltage across R17 | 0 V indicated |
| Voltage across R18 | 0 V indicated |
| Estimated LED current | 21.60 mA |
| Expected network voltage if active | 162 mV |

#### Conclusion

The two nominal 15 Ω resistors form a parallel resistor network
with an equivalent resistance of 7.5 Ω.

No measurable voltage drop was detected across the onboard
resistors during external cable operation.

The onboard network provides an alternative current path
through CN1 pin 19.

This alternative configuration was subsequently verified
during BACKLIGHT-004.

External current limitation remains necessary when operating
the backlight through the original A/K cable.

#### Limitations

The physical dimensions are consistent with a 1206 package.

The individual resistor power rating and the original design
current remain unconfirmed.

---

### BACKLIGHT-002 – Initial LED Current Characterization

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Equipment:** EQ-001, EQ-003, EQ-004, EQ-005<br>
**Evidence:** MEASURED / CALCULATED / OBSERVED

#### Objective

Establish initial backlight operation using an external series
resistor connected to the original A/K cable.

#### Test Configuration

| Parameter | Configuration |
|---|---|
| Power supply | 5 V nominal |
| Positive connection | External red wire A |
| Negative connection | External black wire K |
| CN1 pin 19 | Disconnected |
| CN1 pin 20 | Disconnected |
| Current limitation | External series resistor |

#### Measurement Method

The initial current estimates were calculated from the nominal
supply voltage and measured LED forward voltage.

$$
I_{LED} = \frac{V_{SUPPLY}-V_{LED}}{R_{EXT}}
$$

This calculation assumes negligible voltage losses in the
remaining supply path.

#### Measurement Results

| External resistor | LED voltage | Estimated current |
|---:|---:|---:|
| 1,000 Ω | Not recorded | Not calculated |
| 660 Ω | Not recorded | Not calculated |
| 330 Ω | 2.66 V | 7.09 mA |
| 220 Ω | 2.72 V | 10.36 mA |
| 100 Ω | 2.84 V | 21.60 mA |

#### Initial Experimental Baseline

| Parameter | Value |
|---|---:|
| External supply | 5 V nominal |
| Series resistor | 100 Ω |
| LED voltage | 2.84 V |
| Estimated current | 21.60 mA |
| Estimated LED power | 61.34 mW |
| Estimated resistor dissipation | 46.66 mW |
| Estimated combined power | 108.00 mW |

#### Visual Observations

| External resistance | Observation |
|---:|---|
| 1,000 Ω | Very low brightness |
| 660 Ω | Very low brightness |
| 330 Ω | Weak illumination |
| 220 Ω | Visible illumination |
| 100 Ω | Sufficient brightness for bench testing |

#### Conclusion

The backlight was successfully operated using external
current limitation.

The 100 Ω configuration established the initial experimental
baseline.

Subsequent testing identified additional voltage losses
within the temporary wiring.

The early current calculations may therefore overestimate
the actual operating current.

The extended investigation is documented in BACKLIGHT-005.

---

### BACKLIGHT-003 – Illumination Uniformity

**Date:** 2026-12-26<br>
**Status:** PARTIAL<br>
**Equipment:** EQ-001, EQ-003, EQ-009<br>
**Evidence:** OBSERVED / MEASURED

#### Objective

Investigate the cause of uneven illumination across the
display surface.

#### Visual Observation

One side of the display exhibited significantly higher brightness
than the opposite side.

The brightness difference was visible from both the front and
rear of the display assembly.

The complete display area remained illuminated.

#### Voltage Measurements

| Measurement point | Voltage |
|---|---:|
| Brighter side – upper terminal | 0 V |
| Brighter side – lower terminal | 2.8 V |
| Dimmer side – upper terminal | 2.8 V |
| Dimmer side – lower terminal | 0 V |

The external black backlight wire was used as the voltage reference.

#### Continuity Measurements

| Connection | Resistance |
|---|---:|
| Brighter upper → Dimmer lower | 0.3 Ω |
| Brighter lower → Dimmer upper | 0.3 Ω |

#### Extended Observations

Additional testing was performed at increased backlight currents.

| Configuration | Estimated current | Observation |
|---|---:|---|
| 100 Ω external | 21.60 mA | Uneven illumination |
| 20 Ω external | 46.00 mA | Increased overall brightness |
| 10 Ω external | 61.00 mA | Improved overall brightness |

The brightness difference between opposite sides remained
visible throughout the extended investigation.

No calibrated luminance measurements were performed.

#### Conclusion

The corresponding terminals on both sides are electrically connected.

A complete interruption of either measured supply connection
is unlikely.

The measured terminal voltages do not establish equal current
distribution between individual LED branches.

Potential causes remain under investigation.

- Unequal LED current distribution.
- LED aging.
- Partial LED failure.
- Optical light-guide characteristics.
- Diffuser degradation.
- Mechanical displacement.
- Operation below the intended nominal current.
- Original manufacturing characteristics.

No individual cause has been confirmed.

#### Follow-up

- Record photographs using fixed camera exposure.
- Compare brightness distribution at verified operating currents.
- Investigate the internal optical construction.
- Verify individual LED branches where accessible.
- Evaluate temperature-dependent brightness variation.

---

### BACKLIGHT-004 – Alternative Supply Through CN1 Pin 19

**Date:** Exact measurement date not recorded<br>
**Status:** PASS<br>
**Equipment:** EQ-001, EQ-003, EQ-004, EQ-005, EQ-010<br>
**Evidence:** MEASURED / CALCULATED / OBSERVED

#### Objective

Verify whether the onboard resistor network provides active
current limitation when supplying the LED backlight through
CN1 pin 19.

#### Test Configuration

| Parameter | Configuration |
|---|---|
| Supply voltage | 5 V nominal |
| Positive supply connection | CN1 pin 19 |
| Negative supply connection | Original black wire K |
| Original red wire A | Disconnected |
| CN1 pin 20 | Disconnected |
| External resistor | 100 Ω, 70 Ω and 50 Ω |
| Internal resistor network | R17 and R18 |
| Equivalent internal resistance | 7.5 Ω |

#### Initial Electrical Verification

| Measurement | Result |
|---|---:|
| LED forward voltage | 2.80 V |
| Voltage across R17/R18 | 0.11 V |
| Voltage across external 100 Ω resistor | 1.50 V |
| Current calculated from external resistor | 15.00 mA |
| Current calculated from onboard network | 14.67 mA |

The calculated current values agree within approximately 2.2%.

#### Extended Voltage Measurements

| External resistance | Supply | CN1 pin 19 | A | K | LED voltage | R17 voltage |
|---:|---:|---:|---:|---:|---:|---:|
| 100 Ω | 4.96 V | 3.03 V | 2.89 V | 0.05 V | 2.84 V | 0.13 V |
| 70 Ω | 4.95 V | 3.17 V | 3.01 V | 0.05 V | 2.96 V | 0.16 V |
| 50 Ω | 4.94 V | 3.22 V | 3.02 V | 0.10 V | 2.92 V | 0.16 V |

The voltage measurements were performed sequentially.

Variations in the electrical contacts and measurement conditions
prevent exact voltage balance across all recorded values.

#### Current Calculation

The current through the onboard parallel resistor network
was calculated using the measured resistor voltage drop.

$$
I_{LED} = \frac{V_{R17}}{7.5\ \Omega}
$$

| External resistance | Network voltage | Calculated current |
|---:|---:|---:|
| 100 Ω | 0.130 V | 17.33 mA |
| 70 Ω | 0.160 V | 21.33 mA |
| 50 Ω | 0.160 V | 21.33 mA |
| 50 Ω – 2 V measurement range | 0.170 V | 22.67 mA |
| 50 Ω – repeated measurement | 0.131 V | 17.47 mA |

#### Individual Resistor Verification

| Component | Resistance | Voltage drop | Calculated current |
|---|---:|---:|---:|
| R17 | 15 Ω | 0.170 V | 11.33 mA |
| R18 | 15 Ω | 0.170 V | 11.33 mA |
| Combined | 7.5 Ω | 0.170 V | 22.67 mA |

Both resistors exhibited the same voltage drop.

Assuming nominal resistor values, the calculated current
distribution is approximately equal.

#### Parasitic Resistance Investigation

The following resistance measurements were performed with
the power supply disconnected.

| Measurement | Result |
|---|---:|
| Multimeter test leads | 0.1 Ω |
| Initial cathode-to-ground connection | 9.2 Ω |
| Improved cathode-to-ground connection | 3.4 Ω |
| Corrected cathode connection resistance | Approximately 3.3 Ω |
| CN1 pin 19 to anode A | 7.7 Ω |
| Supply to pin 19 including 100 Ω resistor | 105 Ω |

Additional voltage measurements were performed with five
10 Ω resistors connected in series.

| Measurement | Result |
|---|---:|
| Nominal external resistance | 50 Ω |
| Voltage at resistor chain input | 4.94 V |
| Voltage at resistor chain output | 3.60 V |
| Voltage across complete resistor chain | 1.34 V |
| Approximate voltage across each resistor | 0.230 V |
| Estimated current | 23.0 mA |
| Expected combined resistor voltage | 1.15 V |
| Unexplained voltage difference | 0.19 V |

The observed difference suggests additional voltage losses
within the temporary test assembly.

The individual contributions remain unresolved.

#### Current Stability Assessment

Repeated measurements were performed without intentionally
changing the external resistor configuration.

| Measurement | Network voltage | Calculated current |
|---|---:|---:|
| Initial measurement | 0.170 V | 22.67 mA |
| Repeated measurement | 0.131 V | 17.47 mA |
| Absolute difference | 0.039 V | 5.20 mA |
| Relative current reduction | — | 22.94% |

The observed variation indicates insufficient reproducibility
for precise electrical characterization.

#### Conclusion

The alternative backlight supply path through CN1 pin 19
was successfully verified.

The following findings were established.

- CN1 pin 19 provides a positive backlight supply connection.
- R17 and R18 are active in this configuration.
- Both onboard resistors exhibit matching voltage drops.
- The equivalent onboard resistance is approximately 7.5 Ω.
- The original black cable provides a functional return path.
- CN1 pin 20 is unnecessary for the tested configuration.

The PASS classification applies to verification of the
alternative supply path.

Current stability and direct 5 V operation remain unverified.

> [!WARNING]
> The suitability of direct 5 V operation through CN1 pin 19
> using only the onboard 7.5 Ω resistor network has not
> been established.

#### Follow-up

- Improve electrical connections.
- Verify the loaded supply voltage.
- Repeat current measurements with stable wiring.
- Determine the actual resistor power ratings.
- Establish the intended supply voltage for CN1 pin 19.
- Determine the original backlight operating current.

---

### BACKLIGHT-005 – Extended External Cable Characterization

**Date:** Exact measurement date not recorded<br>
**Status:** PASS<br>
**Equipment:** EQ-001, EQ-003, EQ-004, EQ-005, EQ-010<br>
**Evidence:** MEASURED / CALCULATED / OBSERVED

#### Objective

Verify functional backlight operation with reduced external
series resistance using the original A/K cable.

Record the resulting electrical operating points and investigate
changes in illumination uniformity.

#### Test Configuration

| Parameter | Configuration |
|---|---|
| Power supply | ELEGOO breadboard power supply |
| Nominal voltage | 5 V DC |
| Positive connection | Original red wire A |
| Negative connection | Original black wire K |
| CN1 pin 19 | Disconnected |
| CN1 pin 20 | Disconnected |
| Current limitation | External 10 Ω resistors |
| Onboard resistor network | Inactive |
| Wiring | Temporary breadboard assembly |

#### External Resistor Configurations

| Configuration | Number of 10 Ω resistors | Total nominal resistance |
|---|---:|---:|
| A | 5 | 50 Ω |
| B | 4 | 40 Ω |
| C | 3 | 30 Ω |
| D | 2 | 20 Ω |
| E | 1 | 10 Ω |

#### Current Measurement Method

The voltage across one individual 10 Ω resistor was measured
directly.

The estimated LED current was calculated using Ohm's law.

$$
I_{LED} = \frac{V_R}{10\ \Omega}
$$

This method reduces the influence of unmeasured voltage
losses elsewhere in the supply path.

The calculation assumes that the resistor carries the
complete backlight current.

#### Measurement Results

| External resistance | LED voltage | Voltage across one 10 Ω resistor | Calculated current |
|---:|---:|---:|---:|
| 50 Ω | Not recorded | Not recorded | Unknown |
| 40 Ω | Not recorded | Not recorded | Unknown |
| 30 Ω | Not recorded | Not recorded | Unknown |
| 20 Ω | 3.38 V | 0.460 V | 46.00 mA |
| 10 Ω | 3.60 V | 0.610 V | 61.00 mA |

#### Electrical Power Calculations

| Parameter | 20 Ω configuration | 10 Ω configuration |
|---|---:|---:|
| LED forward voltage | 3.38 V | 3.60 V |
| Calculated LED current | 46.00 mA | 61.00 mA |
| LED electrical power | 155.48 mW | 219.60 mW |
| External resistor dissipation | 42.32 mW | 37.21 mW |
| Combined LED and resistor power | 197.80 mW | 256.81 mW |

#### Current and Power Comparison

| Parameter | Change |
|---|---:|
| External resistance | −50.0% |
| LED forward voltage | +6.5% |
| LED current | +32.6% |
| LED electrical power | +41.2% |

#### Voltage Balance Investigation

| Parameter | 20 Ω configuration | 10 Ω configuration |
|---|---:|---:|
| Nominal supply voltage | 5.00 V | 5.00 V |
| LED forward voltage | 3.38 V | 3.60 V |
| External resistor voltage | 0.92 V | 0.61 V |
| Combined accounted voltage | 4.30 V | 4.21 V |
| Difference from nominal supply | 0.70 V | 0.79 V |

The actual loaded supply voltage was not recorded simultaneously
with the final measurements.

Assuming a constant supply voltage of exactly 5.00 V, the
unaccounted voltage differences would correspond to the
following additional series resistances.

| Configuration | Estimated additional resistance |
|---|---:|
| 20 Ω | 15.22 Ω |
| 10 Ω | 12.95 Ω |

These values are theoretical estimates.

The exact source of the additional voltage losses remains
unconfirmed.

#### Visual Observations

| External resistance | Observation |
|---:|---|
| 50 Ω | Functional illumination |
| 40 Ω | Satisfactory overall brightness |
| 30 Ω | Functional illumination |
| 20 Ω | Increased overall brightness |
| 10 Ω | Improved overall brightness |

The complete display area remained illuminated.

Increasing the estimated LED current improved overall brightness.

The brightness difference between opposite sides persisted.

#### Current Experimental Operating Point

| Parameter | Value |
|---|---|
| Nominal supply voltage | 5 V DC |
| External series resistor | 10 Ω |
| Connection | Original A/K cable |
| Measured LED forward voltage | 3.60 V |
| Measured resistor voltage drop | 0.610 V |
| Calculated LED current | 61.00 mA |
| Calculated LED electrical power | 219.60 mW |
| Calculated resistor dissipation | 37.21 mW |
| CN1 pin 19 | Disconnected |
| CN1 pin 20 | Disconnected |
| Overall brightness | Satisfactory |
| Illumination uniformity | Uneven |
| Continuous operation qualification | Pending |

#### Conclusion

The original backlight cable supports functional operation
with the tested external resistance values.

The final temporary configuration produced an estimated
LED current of approximately 61 mA.

The investigation established sufficient brightness for
initial supervised display integration tests.

The PASS classification applies to functional backlight
operation within the tested configuration.

The permanent current-limiting circuit remains subject
to further verification.

> [!WARNING]
> The 10 Ω resistor value has not been qualified for
> permanent operation.
>
> Replacing the temporary wiring with low-resistance or
> soldered connections may significantly increase the
> LED operating current.
>
> The existing voltage losses must not be relied upon
> as intentional current limitation.

#### Follow-up

- Measure the actual supply voltage under load.
- Verify LED current using an independent measurement method.
- Characterize the complete supply and return paths.
- Determine the rated LED current.
- Evaluate thermal behavior.
- Determine the final current-limiting circuit.
- Investigate PWM brightness control.
- Verify continuous operation under controlled conditions.

---

## 13. Temperature Sensor Investigation

### TEMP-001 – Initial Resistance Measurement

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED

#### Measurement Results

| Parameter | Result |
|---|---:|
| Initial resistance | Approximately 1.92 kΩ |
| Ambient temperature | Not recorded |
| External supply | Disconnected |

#### Conclusion

The additional cable pair provides access to a resistive component.

Its resistance is consistent with several resistive temperature
sensor families.

---

### TEMP-002 – Thermal Response

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** OBSERVED / MEASURED

#### Procedure

The encapsulated component was warmed through finger contact
while monitoring its electrical resistance.

#### Results

| Parameter | Observation |
|---|---|
| Initial resistance | Approximately 1.92 kΩ |
| Response to warming | Increasing resistance |
| Temperature coefficient | Positive |
| Maximum measured resistance | Not recorded |
| Reference temperature | Not recorded |

#### Conclusion

A positive temperature-dependent resistance response was observed.

The component is consistent with a PTC temperature sensor.

The KTY81/210 and KTY81/220 remain possible identification candidates.

---

### TEMP-003 – Temperature Calibration

**Status:** PENDING

#### Planned Measurements

| Temperature | Provisional reference resistance | Actual resistance |
|---:|---:|---|
| 10 °C | 1,772 Ω | Pending |
| 20 °C | 1,922 Ω | Pending |
| 25 °C | 2,000 Ω | Pending |
| 30 °C | 2,080 Ω | Pending |
| 40 °C | 2,245 Ω | Pending |

The provisional reference values require confirmation against
the applicable candidate sensor datasheet.

#### Acceptance Criteria

- Independently measured reference temperature.
- Stable sensor temperature.
- Repeatable resistance readings.
- Documented temperature coefficient.
- Comparison with candidate sensor characteristics.

---

## 14. ESP32 Hardware Verification

### ESP-001 – Development Board Identification

**Status:** PENDING

#### Planned Verification

- Exact ESP32 module identification.
- USB controller identification.
- Flash memory capacity.
- Available GPIOs.
- Board revision.
- USB communication.

---

### ESP-002 – GPIO Output Verification

**Status:** PENDING

#### Test Conditions

The LCD module and external level converters must remain disconnected.

The ESP32 will be powered through USB-C.

#### Measurement Table

| GPIO | Signal | LOW voltage | HIGH voltage | Result |
|---:|---|---|---|---|
| 13 | D0 | Pending | Pending | Pending |
| 14 | D1 | Pending | Pending | Pending |
| 25 | D2 | Pending | Pending | Pending |
| 26 | D3 | Pending | Pending | Pending |
| 27 | D4 | Pending | Pending | Pending |
| 32 | D5 | Pending | Pending | Pending |
| 33 | D6 | Pending | Pending | Pending |
| 23 | D7 | Pending | Pending | Pending |
| 18 | /WR | Pending | Pending | Pending |
| 19 | /CE | Pending | Pending | Pending |
| 21 | C/D | Pending | Pending | Pending |
| 22 | /RESET | Pending | Pending | Pending |

#### Acceptance Criteria

- All twelve GPIOs respond individually.
- Output voltage levels are consistent with ESP32 specifications.
- No unexpected reset occurs.
- Serial communication remains functional.

---

### ESP-003 – Level Converter Verification

**Status:** PENDING

#### Planned Verification

- Direction selection.
- Output enable configuration.
- Input logic levels.
- Output logic levels.
- Individual signal propagation.
- Startup behavior.
- Power sequencing.
- Backfeeding prevention.
- Protection against 5 V exposure at ESP32 GPIOs.

---

## 15. Firmware Verification

### FW-001 – Firmware Compilation

**Status:** PENDING

| Parameter | Result |
|---|---|
| Host operating system | macOS |
| Development environment | Visual Studio Code |
| Arduino framework version | Pending |
| ESP32 board package version | Pending |
| U8g2 library version | Pending |
| Compiler version | Pending |
| Compilation result | Pending |
| Flash utilization | Pending |
| RAM utilization | Pending |

#### Acceptance Criteria

- Successful target compilation.
- No unresolved dependencies.
- No critical compiler warnings.
- Valid ESP32 firmware binary.

---

### FW-002 – Firmware Upload

**Status:** PENDING

#### Acceptance Criteria

- Successful USB communication.
- Successful firmware upload.
- Successful firmware verification.
- Successful ESP32 startup.
- Functional serial diagnostic interface.

---

### FW-003 – Serial Command Verification

**Status:** PENDING

| Command | Expected behavior | Result |
|---|---|---|
| `p` | Sequential GPIO test | Pending |
| `t` | Display initialization | Pending |
| `r` | Display reinitialization | Pending |

Serial diagnostics alone cannot establish successful display
communication.

---

## 16. LCD Functional Verification

### LCD-001 – Hardware Reset

**Status:** PENDING

#### Acceptance Criteria

- Defined reset signal during startup.
- Valid active-LOW reset pulse.
- Correct logic voltage levels.
- Verified reset release.

---

### LCD-002 – Controller Initialization

**Status:** PENDING

#### Planned Verification

- Controller reset.
- Graphics home address.
- Graphics area configuration.
- Display mode configuration.
- Graphics memory initialization.
- Display activation.

#### Acceptance Criteria

A reproducible controller response must be established through
physical display behavior or suitable bus instrumentation.

---

### LCD-003 – First Graphical Output

**Status:** PENDING

#### Planned Test Pattern

- Full-screen border.
- Display identification text.
- Resolution information.
- Animated position indicator.
- Runtime counter.
- Checkerboard pattern.

#### Acceptance Criteria

- Visible graphical content.
- Correct orientation.
- Stable image.
- Repeatable updates.
- Correct screen dimensions.

---

### LCD-004 – Pixel Addressing

**Status:** PENDING

| Test pattern | Expected result | Actual result |
|---|---|---|
| Full white | Uniform pixel state | Pending |
| Full black | Uniform opposite pixel state | Pending |
| Horizontal lines | Correct row addressing | Pending |
| Vertical lines | Correct column addressing | Pending |
| Checkerboard | Correct alternating pixels | Pending |
| Single pixel | Correct coordinate mapping | Pending |
| Screen border | Complete display area | Pending |

The previously observed backlight brightness variation must
be distinguished from LCD pixel addressing defects.

---

### LCD-005 – Contrast Adjustment

**Status:** PENDING

#### Planned Verification

- Determine the visible contrast range.
- Establish the required LCD bias voltage.
- Measure all intermediate bias voltages.
- Verify the control input response.
- Establish a reliable operating point.
- Evaluate temperature dependency.
- Evaluate interaction between contrast and backlight brightness.

---

### LCD-006 – Refresh Performance

**Status:** PENDING

#### Planned Measurements

| Parameter | Result |
|---|---|
| Single framebuffer transfer time | Pending |
| Maximum stable refresh rate | Pending |
| Partial update performance | Pending |
| CPU utilization | Pending |
| Graphical corruption | Pending |

---

## 17. Stability and Endurance Testing

### STAB-001 – Power-Cycle Testing

**Status:** PENDING

#### Planned Procedure

Perform repeated controlled power cycles after validating
the startup and shutdown sequence.

| Parameter | Target |
|---|---:|
| Initial power cycles | 10 |
| Extended power cycles | 100 |
| Expected initialization success rate | 100% |

Record all failed initializations, unexpected resets and
graphical anomalies.

---

### STAB-002 – ESP32 Reset Recovery

**Status:** PENDING

#### Planned Verification

- Software reset.
- Hardware reset.
- Display reinitialization.
- Recovery of graphical output.
- Recovery of peripheral functionality.

---

### STAB-003 – Wireless Communication

**Status:** PENDING

#### Planned Verification

- Wi-Fi connection.
- Wi-Fi reconnection.
- Display updates during network activity.
- MQTT communication.
- Supply voltage stability.
- Graphical integrity.

---

### STAB-004 – Continuous Operation

**Status:** PENDING

#### Planned Test Duration

| Stage | Duration |
|---|---:|
| Initial observation | 15 minutes |
| Short-term operation | 1 hour |
| Extended operation | 6 hours |
| Endurance test | 24 hours |
| Optional long-term test | 7 days |

Extended testing will begin after electrical and functional
operating conditions have been validated.

The final backlight current-limiting configuration must be
verified before continuous operation testing.

#### Parameters to Monitor

- Supply voltage.
- Negative converter output.
- LCD bias voltage.
- Backlight current.
- Backlight forward voltage.
- External resistor temperature.
- Overall power consumption.
- Component temperature.
- Display temperature.
- ESP32 runtime.
- Available heap memory.
- Unexpected resets.
- Communication failures.
- Graphical corruption.
- Contrast stability.
- Backlight brightness stability.

#### Acceptance Criteria

- No unexpected resets.
- No uncontrolled bias voltage changes.
- No visible graphical corruption.
- No abnormal component heating.
- Stable supply voltages.
- Repeatable display operation.
- Stable backlight operating current.
- No progressive brightness degradation.

---

## 18. Consolidated Test Matrix

| Test ID | Description | Status |
|---|---|---|
| HW-001 | Display identification | PASS |
| HW-002 | Component identification | PARTIAL |
| HW-003 | Oscillator marking | OBSERVATION |
| CON-001 | Logic ground | PASS |
| CON-002 | Positive supply | PASS |
| CON-003 | Frame ground | PASS |
| CON-004 | Control interface | PASS |
| CON-005 | Parallel data bus | PASS |
| CON-006 | Font selection | PASS |
| CON-007 | Secondary connector | PARTIAL |
| PSU-001 | External power supply | PASS |
| PSU-002 | Converter connectivity | PASS |
| PSU-003 | Negative voltage generation | PASS |
| PSU-004 | Converter load response | OBSERVATION |
| BIAS-001 | Bias resistor network | PASS |
| BIAS-002 | LM324 supply | PASS |
| BIAS-003 | Transistor identification | PARTIAL |
| CONTRAST-001 | Floating contrast input | INCONCLUSIVE |
| CONTRAST-002 | External pull-down response | PASS |
| BACKLIGHT-001 | Onboard resistor network | PASS |
| BACKLIGHT-002 | Initial LED current characterization | PASS |
| BACKLIGHT-003 | Illumination uniformity | PARTIAL |
| BACKLIGHT-004 | Alternative supply through CN1 pin 19 | PASS |
| BACKLIGHT-005 | Extended external cable characterization | PASS |
| TEMP-001 | Sensor resistance | PASS |
| TEMP-002 | Thermal response | PASS |
| TEMP-003 | Temperature calibration | PENDING |
| ESP-001 | Board verification | PENDING |
| ESP-002 | GPIO verification | PENDING |
| ESP-003 | Level converter verification | PENDING |
| FW-001 | Firmware compilation | PENDING |
| FW-002 | Firmware upload | PENDING |
| FW-003 | Serial commands | PENDING |
| LCD-001 | Hardware reset | PENDING |
| LCD-002 | Controller initialization | PENDING |
| LCD-003 | First graphical output | PENDING |
| LCD-004 | Pixel addressing | PENDING |
| LCD-005 | Contrast adjustment | PENDING |
| LCD-006 | Refresh performance | PENDING |
| STAB-001 | Power-cycle testing | PENDING |
| STAB-002 | Reset recovery | PENDING |
| STAB-003 | Wireless communication | PENDING |
| STAB-004 | Continuous operation | PENDING |

## 19. Investigation Statistics

### 19.1 Current Test Statistics

| Classification | Count | Percentage |
|---|---:|---:|
| PASS | 19 | 44.19% |
| PARTIAL | 4 | 9.30% |
| OBSERVATION | 2 | 4.65% |
| INCONCLUSIVE | 1 | 2.33% |
| FAIL | 0 | 0.00% |
| PENDING | 17 | 39.53% |
| BLOCKED | 0 | 0.00% |
| **Total registered tests** | **43** | **100.00%** |

### 19.2 Investigation Progress

| Parameter | Value |
|---|---:|
| Total registered tests | 43 |
| Tests with recorded results | 26 |
| Tests without recorded results | 17 |
| Tests with PASS classification | 19 |
| Tests requiring additional verification | 5 |
| Recorded observations | 2 |
| Tests with recorded results as percentage of total | 60.47% |

Tests requiring additional verification include PARTIAL
and INCONCLUSIVE classifications.

These statistics describe the current test register.

They do not represent the overall project completion percentage.

### 19.3 Historical Comparison

| Classification | Initial baseline | Current investigation |
|---|---:|---:|
| Total registered tests | 41 | 43 |
| PASS | 17 | 19 |
| PARTIAL | 4 | 4 |
| OBSERVATION | 2 | 2 |
| INCONCLUSIVE | 1 | 1 |
| FAIL | 0 | 0 |
| PENDING | 17 | 17 |
| BLOCKED | 0 | 0 |

A successful electrical verification does not establish
complete functional operation of the display module.

## 20. Outstanding Technical Findings

| ID | Finding | Priority | Status |
|---|---|---|---|
| FIND-001 | Unknown nominal LCD bias voltage | High | Open |
| FIND-002 | Unresolved contrast measurement polarity discrepancy | High | Open |
| FIND-003 | Unknown original contrast control circuit | High | Open |
| FIND-004 | Uneven backlight illumination | Medium | Open |
| FIND-005 | Unknown maximum LED current | High | Open |
| FIND-006 | Unconfirmed temperature sensor model | Medium | Open |
| FIND-007 | Oscillator marking exceeds published specification used for comparison | Medium | Open |
| FIND-008 | Unverified individual LM324 channels | Medium | Open |
| FIND-009 | Unverified ESP32 signal interface | High | Open |
| FIND-010 | Unverified controller communication | High | Open |
| FIND-011 | Unverified power sequencing | High | Open |
| FIND-012 | Unknown total operating current | Medium | Open |
| FIND-013 | Additional voltage losses within temporary backlight wiring | High | Open |
| FIND-014 | Unknown intended supply voltage for CN1 pin 19 | Medium | Open |
| FIND-015 | Unverified permanent backlight current limitation | High | Open |
| FIND-016 | Unknown actual power rating of R17 and R18 | Medium | Open |

Findings represent technical uncertainties requiring additional
investigation.

An open finding does not automatically indicate a hardware defect.

### 20.1 Finding Summary

| Priority | Open findings |
|---|---:|
| High | 9 |
| Medium | 7 |
| Low | 0 |
| **Total** | **16** |

### 20.2 Backlight-Specific Findings

| Finding | Required investigation |
|---|---|
| FIND-004 | Investigate optical construction and LED current distribution |
| FIND-005 | Establish permissible LED operating current |
| FIND-013 | Measure voltage losses under reproducible wiring conditions |
| FIND-014 | Identify original CN1 pin 19 supply requirements |
| FIND-015 | Validate the final backlight current-limiting circuit |
| FIND-016 | Identify resistor manufacturer or verify applicable ratings |

## 21. Measurement Data Storage

Detailed measurement records are maintained separately in CSV format.

| Directory | Contents |
|---|---|
| `measurements/continuity/` | Connector and PCB continuity measurements |
| `measurements/voltage/` | Supply and control voltage measurements |
| `measurements/resistance/` | Component resistance measurements |
| `measurements/current/` | Measured and calculated current values |
| `images/pcb/` | PCB overview photographs |
| `images/components/` | Component identification photographs |
| `images/display/` | Display and illumination photographs |
| `images/test-setup/` | Experimental wiring and test equipment |
| `tests/gpio/` | GPIO verification |
| `tests/display/` | Graphical verification |
| `tests/stability/` | Stability and endurance results |

### 21.1 Measurement Files

| File | Description |
|---|---|
| [continuity.csv](../measurements/continuity/continuity.csv) | Electrical continuity records |
| [voltage.csv](../measurements/voltage/voltage.csv) | Voltage measurements |
| [resistance.csv](../measurements/resistance/resistance.csv) | Resistance measurements |
| [current.csv](../measurements/current/current.csv) | Current measurements and calculations |

### 21.2 Measurement Recording Requirements

Future records should reference the corresponding test identifier.

Where applicable, measurement records should include:

- Test identifier.
- Measurement date.
- Hardware identifier.
- Measurement instrument.
- Measurement range.
- Measurement points.
- Supply configuration.
- External resistance.
- Recorded value.
- Unit.
- Evidence classification.
- Measurement uncertainty.
- Additional observations.

Calculated values must remain distinguishable from directly
measured values.

Unknown measurement values must remain explicitly unspecified.

Measurements performed under different wiring configurations
must be documented separately.

## 22. Future Test Record Template

The following template should be used for additional investigation entries.

```markdown
### TEST-ID – Test Description

**Date:** YYYY-MM-DD<br>
**Status:** PENDING<br>
**Hardware revision:** DUT-001<br>
**Firmware revision:** Commit SHA or version<br>
**Equipment:** Equipment identifiers<br>
**Evidence:** Evidence classification

#### Objective

Describe the purpose of the test.

#### Test Configuration

Document the complete electrical and software configuration.

#### Procedure

1. First step.
2. Second step.
3. Third step.

#### Expected Results

Define the expected behavior and acceptance criteria.

#### Actual Results

Record the observed behavior and measured values.

#### Measurement Uncertainty

Document relevant measurement limitations and uncertainties.

#### Evidence

Reference measurement files, photographs and logs.

#### Analysis

Explain the technical interpretation.

#### Conclusion

Document whether the objective was achieved.

#### Follow-up

List any remaining investigations.
```

## 23. Current Overall Assessment

### 23.1 Confirmed Hardware Findings

The investigation has established the following findings.

- Display and controller identification.
- Digital connector assignment.
- Logic supply connections.
- Internal negative voltage generation.
- LCD bias resistor network.
- Electrical response of the contrast control stage.
- LED backlight functionality.
- Original external backlight cable polarity.
- Onboard parallel backlight resistor network.
- Alternative positive backlight supply through CN1 pin 19.
- Temperature-dependent resistance.
- Positive temperature coefficient of the additional resistive component.

### 23.2 Current Experimental Hardware Configuration

| Parameter | Configuration |
|---|---|
| Display module | Nely NT-G2401281A-FFSESW-NY |
| LCD controller | Toshiba T6963CFG |
| Resolution | 240 × 128 pixels |
| Logic supply | 5 V nominal |
| Negative voltage generation | Onboard cascaded converters |
| Contrast control | External control under investigation |
| Backlight supply | 5 V nominal |
| Backlight connection | Original external A/K cable |
| External backlight resistance | 10 Ω |
| LED forward voltage | 3.60 V in latest test |
| Estimated LED current | 61 mA in latest test |
| Backlight brightness | Satisfactory for initial testing |
| Backlight uniformity | Uneven |
| CN1 pin 19 | Disconnected in current configuration |
| CN1 pin 20 | Disconnected |
| Temperature sensor connection | Electrically separate |
| ESP32 integration | Pending |
| Firmware verification | Pending |
| Graphical output | Pending |
| Continuous operation | Unverified |

The listed values summarize the individual experimental
configurations established during the investigation.

Simultaneous operation of all subsystems has not yet been verified.

### 23.3 Outstanding Development Milestones

The following major milestones remain outstanding.

- Complete hardware photographic documentation.
- Complete measurement data consolidation.
- Reconstruct the verified electrical schematic.
- Identify the exact ESP32 development board.
- Verify ESP32 GPIO operation.
- Verify the level conversion circuitry.
- Establish reliable power sequencing.
- Successfully compile the test firmware.
- Successfully upload the test firmware.
- Initialize the LCD controller.
- Produce visible graphical output.
- Verify functional contrast adjustment.
- Establish a permanent backlight current-limiting circuit.
- Investigate PWM brightness control.
- Complete temperature sensor calibration.
- Verify long-term operating stability.

### 23.4 Overall Hardware Condition

No conclusive evidence of a complete hardware failure has
been identified.

The backlight operates successfully under the recorded
experimental conditions.

The internal negative voltage generation is operational.

The contrast control circuitry responds electrically
to external resistance changes.

The functional condition of the LCD panel, controller,
display memory and individual LCD drivers remains unverified
until graphical communication has been established.

### 23.5 Current Development Priority

The next major development objective is the controlled
integration of the ESP32 development board with the
T6963CFG display controller.

The initial integration will focus on:

1. Hardware documentation and schematic reconstruction.
2. Independent ESP32 GPIO verification.
3. Logic-level interface verification.
4. Controlled LCD reset and startup.
5. Controller initialization.
6. First visible graphical output.
7. Contrast adjustment.
8. Functional and stability verification.

The backlight investigation will remain open for subsequent
electrical qualification and optimization.

## 24. Related Documentation

- [Hardware Analysis](hardware-analysis.md)
- [Component Identification](component-identification.md)
- [Connector Pinout](pinout.md)
- [Power Supply Analysis](power-supply.md)
- [Contrast Control](contrast-control.md)
- [Backlight Analysis](backlight.md)
- [Temperature Sensor](temperature-sensor.md)
- [ESP32 Integration](esp32-integration.md)
- [Project README](../README.md)
- [Project Changelog](../CHANGELOG.md)

---

**Investigation baseline:** December 2026

**Registered tests:** 43

**Tests with recorded results:** 26

**Open technical findings:** 16

**Current milestone:** ESP32 hardware integration and first graphical display output.

**Overall project status:** Active development.