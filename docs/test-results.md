# Test Results and Investigation Log

## 1. Overview

This document provides a consolidated record of the hardware
investigation, electrical measurements and functional verification
of the Nely NT-G2401281A-FFSESW-NY graphical LCD module.

The investigation started on 26 December 2026.

All recorded results are based on the physical hardware sample
available during the project.

The original host controller and manufacturer-specific electrical
schematics were unavailable.

The investigation has progressed from individual component
identification to successful standalone display operation using
an ESP32 microcontroller.

The current breadboard prototype supports:

- Bidirectional 8-bit parallel communication
- Hardware reset
- Controller status register access
- Display SRAM write and read operations
- Text rendering
- Graphical rendering
- Adjustable LCD contrast
- LED backlight operation

This document will be updated as additional hardware and firmware
tests are performed.

> [!IMPORTANT]
> A successful functional test applies exclusively to its documented
> test objective.
>
> Long-term reliability, permanent electrical suitability and
> production PCB qualification require additional verification.

---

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
| SRAM capacity | 32 KiB |
| Interface | 8-bit parallel |
| Communication | Bidirectional |
| Logic supply | 5 V nominal |
| Backlight type | White LED |
| Backlight connection | Separate A/K cable |
| Alternative backlight supply | CN1 pin 19 |
| Negative voltage output | CN1 pin 20 |
| Original host controller | Unavailable |
| Target platform | ESP32 DevKit V1 |

### 2.1 Current Development Configuration

| Parameter | Configuration |
|---|---|
| Hardware schematic | V0.0.2 |
| Diagnostic firmware | V0.0.7 |
| Hardware implementation | Breadboard |
| ESP32 processor | ESP32-D0WD-V3 |
| Silicon revision | v3.1 |
| Display communication | Bidirectional |
| Contrast adjustment | Manual |
| Backlight control | Fixed brightness |
| Temperature sensor | Disconnected |
| Functional display validation | Completed |
| Perfboard prototype | In progress |

---

## 3. Test Equipment

| Equipment ID | Equipment | Purpose |
|---|---|---|
| EQ-001 | BENNING MM 3 | Voltage and resistance measurements |
| EQ-002 | BENNING DUSPOL Digital | Preliminary continuity testing |
| EQ-003 | ELEGOO power supply module | External power supply |
| EQ-004 | Breadboard | Experimental circuits |
| EQ-005 | External resistor assortment | Current limiting and bias testing |
| EQ-006 | 10 kΩ potentiometer | Initial contrast experiments |
| EQ-007 | ESP32 DevKit V1 | Host controller |
| EQ-008 | Apple MacBook Air | Firmware development |
| EQ-009 | Smartphone camera | Photographic documentation |
| EQ-010 | Temporary jumper wires and laboratory leads | Electrical interconnections |
| EQ-011 | 100 kΩ W104 trimmer | Contrast adjustment |
| EQ-012 | 2N2222A transistor | Hardware reset interface |
| EQ-013 | USB-C data cable | Programming and serial communication |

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
- No recorded oscilloscope measurements.
- No recorded logic analyzer measurements.

Calculated values must be interpreted within these limitations.

The breadboard assembly exhibited intermittent contact problems
during several measurements.

Repeated electrical verification is planned using a soldered
perfboard prototype.

---

## 4. Test Result Classification

| Status | Description |
|---|---|
| PASS | Defined test objective successfully verified |
| FAIL | Defined acceptance criteria were not met |
| PARTIAL | Useful results obtained with additional verification required |
| OBSERVATION | Recorded behavior without a final acceptance decision |
| INCONCLUSIVE | Available evidence is insufficient or contradictory |
| PENDING | Test has not yet been performed |
| BLOCKED | Test cannot proceed until a dependency is resolved |

A PASS classification applies exclusively to the documented
test objective.

It does not establish manufacturer compliance, electrical suitability
for permanent operation or long-term reliability.

An unsuccessful individual test run may be followed by a successful
retest after corrective action.

Both results are retained in the investigation history.

---

## 5. Evidence Classification

| Classification | Description |
|---|---|
| MEASURED | Direct physical measurement |
| OBSERVED | Visual or functional observation |
| CALCULATED | Mathematically derived from measured or stated values |
| DOCUMENTED | Manufacturer component specification |
| INFERRED | Technical interpretation supported by available evidence |
| HYPOTHESIS | Proposed explanation requiring verification |
| LOGGED | Recorded firmware or development tool output |

### 5.1 Current Measurement Classification

| Method | Description |
|---|---|
| Direct current measurement | Current measured using an ammeter |
| Resistor voltage calculation | Current calculated from measured resistor voltage |
| Supply voltage calculation | Current estimated from supply voltage, load voltage and nominal resistance |
| Theoretical calculation | Current calculated using assumed operating conditions |

Current values derived from resistor voltage measurements remain
subject to resistor tolerance and measurement uncertainty.

### 5.2 Functional Verification

Functional verification may include:

- Physical display observations
- Serial diagnostic output
- Controller status register readings
- Display RAM readback
- Repeated communication tests
- Comparison of transmitted and received data

Successful serial command execution alone does not establish
successful LCD operation.

---

## 6. Test Identification Convention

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

Repeated tests retain the original test identifier and include
an additional run number or revision where appropriate.

Dates are recorded where supported by the available investigation
records.

Unknown measurement dates remain unspecified.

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

The transistor designated Q1 on the original LCD PCB is
independent of the external ESP32 reset transistor.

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

The installed frequency reference carries a marking above the
maximum oscillator frequency stated in the controller documentation
used during the initial investigation.

The actual operating frequency has not been measured.

Successful display communication and rendering demonstrate
functional operation under the tested conditions.

Compliance with the applicable oscillator specification
remains unverified.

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

| Source | Destination | Resistance |
|---|---|---:|
| U11 pin 14 | CN1 pin 2 | 0.1 Ω |

CN1 pin 2 is connected to logic ground.

---

### CON-002 – Positive Supply Identification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Equipment:** EQ-001<br>
**Evidence:** MEASURED

| Source | Destination | Resistance |
|---|---|---:|
| U11 pin 28 | CN1 pin 3 | 0.1 Ω |

CN1 pin 3 is connected to the positive logic supply.

---

### CON-003 – Frame Ground Identification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED

| Source | Destination | Resistance |
|---|---|---:|
| CN1 pin 1 | Metal frame | 0.1 Ω |
| CN1 pin 1 | CN1 pin 2 | >200 Ω |
| CN1 pin 2 | CN1 pin 3 | >200 Ω |

CN1 pin 1 is connected to the metal display frame.

No direct low-resistance connection between frame ground and
logic ground was identified.

No low-resistance short circuit between the positive supply
and logic ground was detected.

---

### CON-004 – Control Signal Verification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED

| CN1 Pin | Signal | U10 Pin | Result |
|---:|---|---:|---|
| 5 | WR_N | 18 | 0.1 Ω |
| 6 | RD_N | 19 | 0.1 Ω |
| 7 | CE_N | 20 | Continuity confirmed |
| 8 | C_D | 21 | Continuity confirmed |
| 9 | RESET_N | 2 | 0.2 Ω |

The control signal assignments were verified through continuity
measurements at the controller terminals and associated PCB vias.

Subsequent functional testing confirmed controller communication.

---

### CON-005 – Parallel Data Bus Verification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED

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

All eight parallel data lines were successfully traced.

Functional verification was subsequently performed using
the display RAM write/read test.

---

### CON-006 – Font Selection Verification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED / DOCUMENTED

| Signal | Controller pin | Connection |
|---|---:|---|
| FS0 | U10 pin 8 | Logic ground |
| FS1 | U10 pin 9 | CN1 pin 18 |

#### Resulting Configuration

| CN1 Pin 18 | Character format | Characters per row |
|---|---|---:|
| LOW | 8 × 8 | 30 |
| HIGH | 6 × 8 | 40 |

The current prototype connects FS1 to ground.

The resulting configuration uses 30 character positions per row
and 16 text rows.

Visible text output was successfully established.

The alternative hardware font configuration remains untested.

---

### CON-007 – Secondary Connector Verification

**Date:** 2026-12-26<br>
**Status:** PARTIAL<br>
**Evidence:** MEASURED

| CN1 | CN2 | Result |
|---:|---:|---|
| Pin 2 | Pin 2 | Continuity confirmed |
| Pin 3 | Pin 3 | Continuity confirmed |
| Pin 4 | Pin 4 | Continuity confirmed |

Partial electrical equivalence between CN1 and CN2 has been verified.

The remaining connections have not been individually tested.

---

## 9. Power Supply Investigation

### PSU-001 – External Supply Verification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Equipment:** EQ-001, EQ-003<br>
**Evidence:** MEASURED

| Output | Observed voltage |
|---|---:|
| 3.3 V output | Approximately 3.3 V |
| 5 V output | Approximately 5 V |

Both output voltages were available for experimental testing.

Supply ripple, transient response and current capability
remain uncharacterized.

---

### PSU-002 – Voltage Converter Connectivity

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED

| Source | Destination | Result |
|---|---|---|
| U6 pin 8 | CN1 pin 3 | Continuity |
| U6 pin 3 | CN1 pin 2 | Continuity |
| U7 pin 8 | CN1 pin 3 | Continuity |
| U7 pin 3 | U6 pin 5 | Continuity |
| U7 pin 5 | Q1 single terminal | Continuity |

The physical connections are consistent with a cascaded
negative voltage converter configuration.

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

Both internal voltage converters demonstrated negative
voltage generation.

An additional external negative voltage generator was unnecessary
for the tested prototype.

The difference between VDD and VEE must be distinguished from
the actual LCD operating voltage difference between VDD and V0.

---

### PSU-004 – Converter Response Under Load

**Date:** 2026-12-26<br>
**Status:** OBSERVATION<br>
**Evidence:** MEASURED

| Contrast configuration | U7 output |
|---|---:|
| Floating input | −14.8 V |
| 100 kΩ pull-down | −13.8 V |

The magnitude of the negative supply decreased by approximately
1 V after changing the contrast input configuration.

The total converter output current was not measured.

The cause of the voltage change requires additional
characterization.

---

### 9.1 Additional Supply Observations

During subsequent ESP32 integration testing, variations in the
display supply voltage were observed.

Recorded supply values included:

| Measurement | Voltage |
|---|---:|
| Observation 1 | 4.54 V |
| Observation 2 | 4.60 V |
| Observation 3 | 4.67 V |
| Observation 4 | 4.72 V |
| Observation 5 | 4.83 V |
| Observation 6 | 4.86 V |
| Observation 7 | 4.92 V |
| Observation 8 | 4.95 V |

These values originate from different experimental configurations.

They do not represent a controlled supply stability test.

Temporary breadboard connections were identified as a source
of measurement variability.

Replacing the external power supply module did not independently
resolve the missing display output.

The actual display output problem was subsequently traced to
insufficient negative contrast voltage.

---

## 10. LCD Bias Network

### BIAS-001 – Resistor Identification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** OBSERVED / MEASURED / CALCULATED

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

The measured total resistance matches the calculated nominal
resistance of the main bias resistor network.

The component designators in this section refer to the
original LCD PCB.

---

### BIAS-002 – Operational Amplifier Supply Verification

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED

| Source | Destination | Result |
|---|---|---|
| U9 pin 4 | CN1 pin 3 | Continuity |
| U9 pin 11 | R6 | Continuity |
| R1 right terminal | CN1 pin 3 | Continuity |
| R6 | Q1 upper-right terminal | Continuity |

The positive supply and controlled lower supply connections
of the LM324 were identified.

Individual amplifier channel connections and output voltages
remain subject to further verification.

---

### BIAS-003 – Transistor Junction Verification

**Date:** 2026-12-26<br>
**Status:** PARTIAL<br>
**Equipment:** EQ-001<br>
**Evidence:** MEASURED / INFERRED

#### Test Conditions

- Display disconnected from power supply.
- Multimeter configured for diode testing.
- Original onboard Q1 installed on the PCB.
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
| Logic supply | 5 V nominal |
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

Determine whether an external resistor connected between
CN1 pin 4 and logic ground affects the internal bias circuitry.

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
| Probable emitter-to-base voltage | 0.58 V |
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

The scope of this successful test is limited to the
electrical response.

---

### CONTRAST-003 – Negative Contrast Voltage Investigation

**Status:** PASS<br>
**Equipment:** EQ-001, EQ-003, EQ-004, EQ-005, EQ-007, EQ-011<br>
**Evidence:** MEASURED / OBSERVED / LOGGED

#### Objective

Investigate the missing visible display output after successful
controller communication and display RAM verification.

#### Initial Conditions

- LCD controller communication established.
- Hardware reset operational.
- Controller status register accessible.
- Display RAM write/read test successful.
- No visible text or graphics output.

#### Additional Observation

A brief visible line appeared during removal of the external
display supply.

This observation indicated a possible dependency between
display visibility and changing electrical conditions.

#### Negative Supply Identification

CN1 pin 20 was measured relative to logic ground.

| Measurement point | Voltage |
|---|---:|
| CN1 pin 20 | −14.2 V |

CN1 pin 20 was subsequently identified as the negative
voltage output VEE.

#### Experimental Measurements

| V0 relative to GND | Display observation |
|---:|---|
| Approximately +3.21 V | Blank |
| Approximately 0 V | Blank |
| Approximately −9.7 V | Blank |
| Approximately −10.38 V | Blank |
| Approximately −11.1 V | Faint visible output |
| Approximately −12.4 V | Readable display |

An additional recorded operating condition was:

| Measurement point | Voltage |
|---|---:|
| VDD | +4.86 V |
| V0 | −9.70 V |
| VEE | −13.67 V |

The display remained visually blank under this condition.

#### Conclusion

The first faint visible display output was obtained at
approximately −11.1 V.

The investigation established the requirement for a sufficiently
negative contrast control voltage on the investigated module.

---

### CONTRAST-004 – Functional Contrast Adjustment

**Status:** PASS<br>
**Hardware revision:** V0.0.2<br>
**Firmware revision:** V0.0.7<br>
**Evidence:** MEASURED / OBSERVED

#### Objective

Establish a functional and manually adjustable contrast circuit.

#### Final Experimental Configuration

| Component | Value |
|---|---|
| PR1 | 100 kΩ W104 trimmer |
| R2 | 10 kΩ fixed resistor |
| Negative voltage source | CN1 pin 20 |
| Contrast input | CN1 pin 4 |
| Reference | Common GND |

#### Electrical Connections

| Source | Destination |
|---|---|
| CN1 pin 20 | R2 |
| R2 | PR1 outer terminal |
| Opposite PR1 terminal | GND |
| PR1 wiper | CN1 pin 4 |

#### Results

| Parameter | Result |
|---|---|
| V0 operating point | Approximately −12.4 V |
| Manual adjustment | Functional |
| Text readability | PASS |
| Graphics visibility | PASS |
| Display operation | PASS |

At a nominal supply voltage of 5 V:

$$
V_{LCD} = V_{DD} - V_0
$$

$$
V_{LCD} = 5.0V - (-12.4V)
$$

$$
V_{LCD} = 17.4V
$$

This represents a calculated voltage difference using the
nominal supply voltage.

#### Conclusion

A functional contrast operating point was established.

The previously missing display output was resolved through
the external negative contrast adjustment circuit.

The permissible operating range and temperature dependency
remain unverified.

---

## 12. LED Backlight Investigation

Detailed electrical analysis, circuit reconstruction and power
calculations are documented in [Backlight Analysis](backlight.md).

### BACKLIGHT-001 – Onboard Resistor Network

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Equipment:** EQ-001, EQ-003, EQ-004, EQ-005<br>
**Evidence:** MEASURED / OBSERVED / CALCULATED / INFERRED

#### Component Identification

| Parameter | R17 | R18 |
|---|---|---|
| Component marking | 150 | 150 |
| Nominal resistance | 15 Ω | 15 Ω |
| Approximate length | 3.0 mm | 3.0 mm |
| Approximate width | 1.6 mm | 1.6 mm |
| Probable package | 1206 | 1206 |
| Actual power rating | Unknown | Unknown |

#### Resistance Measurements

| Measurement | Result |
|---|---:|
| R17 left to A | 7.5 Ω |
| R17 right to A | 0.1 Ω |
| R18 left to A | 7.5 Ω |
| R18 right to A | 0.1 Ω |
| CN1 pin 19 to A | 7.7 Ω |
| CN1 pin 19 to K | >200 Ω |
| CN1 pin 20 to K | >200 Ω |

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

External current limitation remains necessary when operating
the backlight through the original A/K cable.

---

### BACKLIGHT-002 – Initial LED Current Characterization

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Equipment:** EQ-001, EQ-003, EQ-004, EQ-005<br>
**Evidence:** MEASURED / CALCULATED / OBSERVED

#### Test Configuration

| Parameter | Configuration |
|---|---|
| Power supply | 5 V nominal |
| Positive connection | External red wire A |
| Negative connection | External black wire K |
| CN1 pin 19 | Disconnected |
| CN1 pin 20 | Disconnected |
| Current limitation | External series resistor |

#### Calculation Method

$$
I_{LED} = \frac{V_{SUPPLY}-V_{LED}}{R_{EXT}}
$$

This calculation assumes negligible voltage losses in the
remaining supply path.

#### Measurement Results

| External resistor | LED voltage | Estimated current | Observation |
|---:|---:|---:|---|
| 1,000 Ω | Not recorded | Unknown | Very low brightness |
| 660 Ω | Not recorded | Unknown | Very low brightness |
| 330 Ω | 2.66 V | 7.09 mA | Weak illumination |
| 220 Ω | 2.72 V | 10.36 mA | Visible illumination |
| 100 Ω | 2.84 V | 21.60 mA | Suitable for bench testing |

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

#### Conclusion

The backlight was successfully operated using external
current limitation.

Subsequent testing identified additional voltage losses
within the temporary wiring.

The early current calculations may therefore overestimate
the actual operating current.

---

### BACKLIGHT-003 – Illumination Uniformity

**Date:** 2026-12-26<br>
**Status:** PARTIAL<br>
**Equipment:** EQ-001, EQ-003, EQ-009<br>
**Evidence:** OBSERVED / MEASURED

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
| Brighter upper to dimmer lower | 0.3 Ω |
| Brighter lower to dimmer upper | 0.3 Ω |

#### Extended Observations

| Configuration | Estimated current | Observation |
|---|---:|---|
| 100 Ω external | 21.60 mA | Uneven illumination |
| 20 Ω external | 46.00 mA | Increased overall brightness |
| 10 Ω external | 61.00 mA | Improved overall brightness |

The brightness difference between opposite sides remained visible.

No calibrated luminance measurements were performed.

#### Potential Causes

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

#### Parasitic Resistance Investigation

The following measurements were performed with the power
supply disconnected.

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

#### Current Stability Assessment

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

The onboard R17 and R18 resistor network is active in this
configuration.

CN1 pin 19 remains disconnected in the current prototype.

> [!WARNING]
> The suitability of direct 5 V operation through CN1 pin 19
> using only the onboard 7.5 Ω resistor network has not
> been established.

---

### BACKLIGHT-005 – Extended External Cable Characterization

**Date:** Exact measurement date not recorded<br>
**Status:** PASS<br>
**Equipment:** EQ-001, EQ-003, EQ-004, EQ-005, EQ-010<br>
**Evidence:** MEASURED / CALCULATED / OBSERVED

#### Test Configuration

| Parameter | Configuration |
|---|---|
| Power supply | ELEGOO breadboard power supply |
| Nominal voltage | 5 V DC |
| Positive connection | Original red wire A |
| Negative connection | Original black wire K |
| CN1 pin 19 | Disconnected |
| CN1 pin 20 | Disconnected during this test |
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

The voltage across one individual 10 Ω resistor was measured.

$$
I_{LED} = \frac{V_R}{10\ \Omega}
$$

This method reduces the influence of unmeasured voltage
losses elsewhere in the supply path.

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

The brightness difference between opposite sides persisted.

#### Conclusion

The final temporary configuration produced an estimated LED
current of approximately 61 mA.

The investigation established sufficient brightness for
initial supervised display integration tests.

> [!WARNING]
> The 10 Ω resistor value has not been qualified for
> permanent operation.
>
> Replacing the temporary wiring with low-resistance or
> soldered connections may significantly increase the
> LED operating current.
>
> Existing wiring losses must not be relied upon as
> intentional current limitation.

---

### BACKLIGHT-006 – Integrated Display Backlight Operation

**Status:** PASS<br>
**Hardware revision:** V0.0.2<br>
**Evidence:** OBSERVED

#### Objective

Verify backlight operation within the assembled ESP32
display prototype.

#### Configuration

| Parameter | Configuration |
|---|---|
| Backlight supply | External +5 V |
| External resistor | R1 – 10 Ω |
| Positive connection | Red LED_A cable |
| Negative connection | Black LED_K cable |
| CN1 pin 19 | Unconnected |
| CN1 pin 20 | Connected to contrast circuit |
| PWM control | Not installed |

#### Results

- Backlight operation established.
- Display readable after contrast adjustment.
- Backlight operating independently of ESP32 control.

#### Conclusion

Functional backlight operation was established within the
integrated breadboard prototype.

The previously calculated 61 mA operating current originates
from BACKLIGHT-005.

A new current measurement under final integrated operating
conditions remains pending.

---

## 13. Temperature Sensor Investigation

### TEMP-001 – Initial Resistance Measurement

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** MEASURED

| Parameter | Result |
|---|---|
| Initial resistance | Approximately 1.92 kΩ |
| Ambient temperature | Not recorded |
| External supply | Disconnected |

The additional cable pair provides access to a resistive component.

Its resistance is consistent with several resistive temperature
sensor families.

---

### TEMP-002 – Thermal Response

**Date:** 2026-12-26<br>
**Status:** PASS<br>
**Evidence:** OBSERVED / MEASURED

The encapsulated component was warmed through finger contact
while monitoring its electrical resistance.

| Parameter | Observation |
|---|---|
| Initial resistance | Approximately 1.92 kΩ |
| Response to warming | Increasing resistance |
| Temperature coefficient | Positive |
| Maximum measured resistance | Not recorded |
| Reference temperature | Not recorded |

A positive temperature-dependent resistance response was observed.

The KTY81/210 and KTY81/220 remain possible identification candidates.

---

### TEMP-003 – Temperature Calibration

**Status:** PENDING

| Temperature | Provisional reference resistance | Actual resistance |
|---:|---:|---|
| 10 °C | 1,772 Ω | Pending |
| 15 °C | 1,847 Ω | Pending |
| 20 °C | 1,922 Ω | Pending |
| 25 °C | 2,000 Ω | Pending |
| 30 °C | 2,080 Ω | Pending |
| 35 °C | 2,162.5 Ω | Pending |
| 40 °C | 2,245 Ω | Pending |

The reference values are based on the candidate KTY81/210
characteristic.

The values at 15 °C and 35 °C are interpolated.

#### Acceptance Criteria

- Independently measured reference temperature.
- Stable sensor temperature.
- Repeatable resistance readings.
- Documented temperature coefficient.
- Comparison with candidate sensor characteristics.

---

### TEMP-004 – ESP32 ADC Interface Verification

**Status:** PENDING

| Parameter | Proposed configuration |
|---|---|
| ESP32 board pin | D34 |
| ADC input | ADC1_CH6 |
| Supply | ESP32 3V3 |
| Reference resistor | 2.2 kΩ |
| Optional filter capacitor | 100 nF |
| Sensor connections | TEMP_R and TEMP_B |

#### Planned Verification

- Verify electrical isolation.
- Investigate sensor polarity.
- Verify reference resistor value.
- Verify ADC calibration.
- Test known substitute resistors.
- Verify resistance calculation.
- Evaluate measurement noise.
- Evaluate sensor self-heating.

---

### TEMP-005 – Temperature-Dependent Contrast Characterization

**Status:** PENDING

#### Objective

Establish the relationship between LCD panel temperature
and optimum contrast voltage.

| Temperature | VDD | VEE | Optimum V0 |
|---:|---|---|---|
| 10 °C | Pending | Pending | Pending |
| 15 °C | Pending | Pending | Pending |
| 20 °C | Pending | Pending | Pending |
| 25 °C | Pending | Pending | Pending |
| 30 °C | Pending | Pending | Pending |
| 35 °C | Pending | Pending | Pending |
| 40 °C | Pending | Pending | Pending |

The historical operating point of approximately −12.4 V
cannot be assigned to a specific temperature.

See [Temperature Sensor Investigation](temperature-sensor.md).

---

## 14. ESP32 Hardware Verification

### ESP-001 – Development Board Identification

**Status:** PARTIAL<br>
**Equipment:** EQ-007, EQ-008, EQ-013<br>
**Evidence:** OBSERVED / LOGGED

#### Hardware Identification

| Parameter | Result |
|---|---|
| Development board | ESP32 DevKit V1 |
| Header configuration | 30 pins |
| USB connector | USB-C |
| USB serial converter | CP2102 |
| Processor | ESP32-D0WD-V3 |
| Silicon revision | v3.1 |
| Architecture | Xtensa LX6 |
| CPU cores | 2 |
| CPU frequency | 240 MHz |
| Crystal frequency | 40 MHz |
| Flash capacity | 4 MB |
| Flash manufacturer ID | 0x5E |
| Flash device ID | 0x4016 |
| Exact development PCB revision | Unconfirmed |

#### USB Identification

```text
/dev/cu.usbserial-0001

USB VID:PID=10C4:EA60
CP2102 USB to UART Bridge Controller
```

#### esptool Identification

```text
Chip is ESP32-D0WD-V3 (revision v3.1)
Crystal is 40MHz

Manufacturer: 5e
Device: 4016
Detected flash size: 4MB
Flash voltage set by a strapping pin to 3.3V
```

#### Conclusion

The installed ESP32 processor, flash capacity and USB serial
interface were successfully identified.

The exact development board manufacturing revision remains
unconfirmed.

---

### ESP-002 – GPIO Output Verification

**Status:** PASS<br>
**Firmware revision:** V0.0.2<br>
**Equipment:** EQ-001, EQ-007, EQ-008<br>
**Evidence:** MEASURED / OBSERVED

#### Test Conditions

- LCD disconnected.
- External interface disconnected.
- ESP32 powered through USB-C.
- GPIO diagnostic firmware installed.

#### Measurement Results

| ESP32 Board | GPIO | Signal | LOW | HIGH | Result |
|---|---:|---|---:|---:|---|
| D13 | 13 | D0 | 0 V | 3.26 V | PASS |
| D14 | 14 | D1 | 0 V | 3.26 V | PASS |
| D25 | 25 | D2 | 0 V | 3.26 V | PASS |
| D26 | 26 | D3 | 0 V | 3.26 V | PASS |
| D27 | 27 | D4 | 0 V | 3.26 V | PASS |
| D32 | 32 | D5 | 0 V | 3.26 V | PASS |
| D33 | 33 | D6 | 0 V | 3.26 V | PASS |
| D23 | 23 | D7 | 0 V | 3.26 V | PASS |
| D18 | 18 | WR_N | 0 V | 3.26 V | PASS |
| D19 | 19 | CE_N | 0 V | 3.26 V | PASS |
| D21 | 21 | C_D | 0 V | 3.26 V | PASS |
| D22 | 22 | RESET/Q1 | 0 V | 3.26 V | PASS |

The ESP32 3V3 supply was also measured at approximately 3.26 V.

#### Conclusion

All twelve GPIOs assigned to the original write-only interface
responded to the diagnostic firmware.

The additional D4 read control signal was tested separately
during subsequent development.

---

### ESP-003 – Level Converter Verification

**Status:** PARTIAL<br>
**Hardware revision:** V0.0.2<br>
**Evidence:** MEASURED / CALCULATED / OBSERVED

#### Original Concept

The initial interface proposed two SN74HCT245 octal
bus transceivers.

These devices were not installed in the current prototype.

The implemented interface uses passive resistor networks.

#### Implemented Configuration

| Component function | Resistance | Quantity |
|---|---:|---:|
| Data bus series resistor | 5 kΩ | 8 |
| Data bus pull-down resistor | 10 kΩ | 8 |
| Control signal series resistor | 1 kΩ | 4 |
| RD_N pull-up resistor | 10 kΩ | 1 |

A sample of the nominal 5 kΩ resistors was measured
at approximately 5.07 kΩ.

#### Calculated Read Voltage

$$
V_{ESP32} = 5.0V \times \frac{10000}{5000+10000}
$$

$$
V_{ESP32} \approx 3.33V
$$

#### Static Read Measurements

| ESP32 Board | LCD signal | Measured HIGH |
|---|---|---:|
| D13 | D0 | 3.04 V |
| D14 | D1 | 3.04 V |
| D32 | D5 | 3.04 V |

#### Additional Observations

During an early interface test, data line voltages between
approximately 1.87 V and 1.89 V were observed.

The external display supply had inadvertently remained switched
off during part of the investigation.

After enabling the external supply, approximately 3.2 V was
observed during the static HIGH test.

The LOW test produced approximately 0 V.

#### Functional Verification

| Test | Result |
|---|---|
| ESP32 to LCD communication | PASS |
| LCD to ESP32 communication | PASS |
| Status register access | PASS |
| RAM write/read | PASS |
| Power-off isolation | Pending |
| Worst-case voltage compatibility | Pending |
| High-speed signal integrity | Pending |

#### Conclusion

The passive resistor interface supports functional bidirectional
communication under the tested operating conditions.

The interface has not been fully qualified across all supply
voltages and power sequencing conditions.

---

### ESP-004 – Integrated Signal and Wiring Verification

**Status:** PASS<br>
**Hardware revision:** V0.0.2<br>
**Evidence:** MEASURED / OBSERVED

#### Data Bus Wiring Fault

During initial testing, LCD D6 remained at approximately
0.59 V regardless of the requested output state.

| Parameter | Finding |
|---|---|
| LCD signal | D6 |
| LCD connector | CN1 pin 16 |
| Intended ESP32 connection | D33 |
| Actual temporary connection | D35 |
| Observed voltage | Approximately 0.59 V |

The jumper wire had been installed on D35 instead of D33.

D33 was initially unconnected.

The jumper was moved to the correct ESP32 pin.

Subsequent testing confirmed the expected signal behavior.

#### Control Signal Verification

| Test state | CN1 pin 5 WR_N | CN1 pin 7 CE_N | CN1 pin 8 C_D |
|---|---:|---:|---:|
| Idle | 3.26 V | 3.26 V | 0 V |
| WR active | 0 V | 3.26 V | 0 V |
| CE active | 3.26 V | 0 V | 0 V |
| C/D HIGH | 3.26 V | 3.26 V | 3.26 V |
| Idle restored | 3.26 V | 3.26 V | 0 V |

#### Read Enable Verification

| RD_N state | CN1 pin 6 |
|---|---:|
| Inactive | 3.25 V |
| Active | 0.30 V |
| Inactive after release | 3.25 V |

#### Final GPIO Assignment

| LCD Signal | CN1 | ESP32 |
|---|---:|---|
| D0 | 10 | D13 |
| D1 | 11 | D14 |
| D2 | 12 | D25 |
| D3 | 13 | D26 |
| D4 | 14 | D27 |
| D5 | 15 | D32 |
| D6 | 16 | D33 |
| D7 | 17 | D23 |
| WR_N | 5 | D18 |
| RD_N | 6 | D4 |
| CE_N | 7 | D19 |
| C_D | 8 | D21 |
| RESET_N | 9 | D22 via Q1 |

#### Conclusion

The corrected wiring and control signal configuration
successfully supported subsequent controller communication
and display memory tests.

---

## 15. Firmware Verification

### FW-001 – Firmware Compilation

**Status:** PASS<br>
**Equipment:** EQ-007, EQ-008<br>
**Evidence:** LOGGED

#### Development Environment

| Parameter | Result |
|---|---|
| Host operating system | macOS |
| Host architecture | x86_64 |
| Development environment | Visual Studio Code |
| PlatformIO Core | 6.2.0 |
| Espressif32 platform | 6.12.0 |
| Arduino ESP32 Core | 2.0.17 |
| Compiler toolchain | Xtensa ESP32 8.4.0 |
| Upload utility | esptool.py 4.9.0 |
| Graphics implementation | Custom driver |
| U8g2 dependency | None |

#### Initial Installation Problems

The original Espressif32 platform installation used version 9.0.0.

A toolchain download stalled during dependency resolution.

The following temporary download size was observed:

```text
779427840 bytes
```

Multiple concurrent PlatformIO project initialization processes
were identified.

The stalled initialization processes were terminated.

The project was subsequently configured to use Espressif32
platform version 6.12.0.

An additional SCons error was observed during an initial build.

```text
TypeError: unsupported operand type(s)
for +: '_Null' and 'str'
```

A subsequent build completed successfully.

#### Initial Firmware Build Results

| Parameter | Result |
|---|---:|
| RAM utilization | 6.6% |
| RAM used | 21,464 bytes |
| Flash utilization | 20.4% |
| Flash used | 267,109 bytes |
| Build result | SUCCESS |

The recorded memory utilization belongs to the initial
serial test firmware.

It must not be interpreted as the memory utilization
of firmware V0.0.7.

#### Validated Configuration

```ini
[platformio]
default_envs = esp32devkit

[env:esp32devkit]
platform = espressif32@6.12.0
board = esp32doit-devkit-v1
framework = arduino

monitor_speed = 115200
upload_speed = 57600

build_flags =
    -Wall
    -Wextra
```

#### Conclusion

Successful ESP32 firmware compilation and binary generation
were established.

---

### FW-002 – Firmware Upload

**Status:** PASS<br>
**Evidence:** LOGGED / OBSERVED

#### Run 1 – Initial Upload

| Parameter | Configuration |
|---|---|
| Serial port | /dev/cu.usbserial-0001 |
| Upload speed | 115200 baud |
| External hardware | Disconnected |
| Result | FAIL |

The upload process stopped responding during flash programming.

```text
StopIteration

A fatal error occurred:
The chip stopped responding.
```

#### Intermediate Hardware Verification

The esptool flash identification command completed successfully.

```text
Manufacturer: 5e
Device: 4016
Detected flash size: 4MB
```

#### Run 2 – Reduced Upload Speed

| Parameter | Configuration |
|---|---|
| Upload speed | 57600 baud |
| Serial monitor | 115200 baud |
| Flash programming | PASS |
| Data hash verification | PASS |
| Automatic reset | PASS |
| Total operation duration | 49.11 seconds |
| Result | SUCCESS |

#### Serial Startup Verification

```text
ESP32 Nely Hardware Test
```

#### Conclusion

Successful firmware upload and execution were established
after reducing the upload speed to 57600 baud.

The exact underlying cause of the original upload interruption
remains unconfirmed.

---

### FW-003 – Serial Command Verification

**Status:** PARTIAL<br>
**Firmware revision:** V0.0.7<br>
**Evidence:** LOGGED / OBSERVED

#### Available Commands

| Command | Function |
|---|---|
| `help` | Command overview |
| `idle` | Set bus idle state |
| `reset` | Hardware reset |
| `status` | Read LCD status |
| `scan` | Perform 20 status reads |
| `read` | Static status read |
| `bus` | Show data bus levels |
| `monitor` | Continuous status monitoring |
| `stop` | Stop diagnostics |
| `ram` | Display RAM write/read test |
| `init30` | Initialize 30-column configuration |
| `init40` | Initialize 40-column configuration |
| `text` | Text rendering |
| `text40` | Experimental 40-column text |
| `fill` | Enable all pixels |
| `clear` | Clear display pixels |
| `bars` | Horizontal bars |
| `bars40` | Experimental 40-byte graphical rows |
| `checker` | Checkerboard pattern |
| `off` | Disable display output |

#### Confirmed Diagnostic Functions

- Serial communication
- Hardware reset
- Status register access
- Repeated status scanning
- RAM write/read testing
- Controller initialization
- Text output
- Graphics output

A complete command-by-command regression test remains pending.

The original proposed single-character commands were superseded
by the current diagnostic command interface.

---

## 16. LCD Functional Verification

### LCD-001 – Hardware Reset

**Status:** PARTIAL<br>
**Hardware revision:** V0.0.2<br>
**Evidence:** MEASURED / OBSERVED

#### Implemented Circuit

| Component | Value |
|---|---|
| Q1 | 2N2222A NPN |
| R3 | 1 kΩ |
| R4 | 100 kΩ |
| Control input | ESP32 D22 |
| Reset output | CN1 pin 9 |

#### Reset Measurements

| Test state | RESET_N voltage |
|---|---:|
| Inactive | 4.88 V |
| Active | 0.04 V |
| Inactive after release | 4.88 V |

#### Reset Logic

| ESP32 D22 | Q1 | LCD RESET_N |
|---|---|---|
| LOW | OFF | HIGH |
| HIGH | ON | LOW |

#### Functional Result

The reset interface successfully asserted and released
the LCD reset signal.

Subsequent controller communication was successful.

The static electrical reset function passed.

Reset pulse timing and automatic startup behavior have not
yet been independently verified using an oscilloscope.

---

### LCD-002 – Controller Initialization

**Status:** PASS<br>
**Firmware revision:** V0.0.7<br>
**Evidence:** LOGGED / OBSERVED

#### Initialization Output

```text
=== LCD INITIALIZATION ===

LCD reset OK
Text home    = 0x0000
Graphic home = 0x0400
Bytes/row    = 30
Status       = 0x2B

Initialization sequence sent.
```

#### Configuration

| Parameter | Value |
|---|---|
| Text home address | 0x0000 |
| Graphics home address | 0x0400 |
| Bytes per graphics row | 30 |
| Text columns | 30 |
| Text rows | 16 |
| Character format | 8 × 8 |

#### Conclusion

Controller initialization was followed by successful memory
readback, text rendering and graphical display output.

---

### LCD-003 – First Graphical Output

**Status:** PARTIAL<br>
**Firmware revision:** V0.0.7<br>
**Evidence:** OBSERVED

#### Initial Attempts

Early graphical output attempts produced no visible display
content.

The following configurations were investigated:

- Write-only communication
- Alternative write signal sequencing
- Extended command delays
- Different graphical row widths
- Text mode
- Graphics mode
- Backlight enabled
- Backlight disabled
- Alternative external power supply
- Different contrast resistor configurations

Successful communication was subsequently established through
status register and RAM readback verification.

#### Successful Output

Visible graphical output was established after adjusting
the contrast input to approximately −12.4 V.

| Acceptance criterion | Result |
|---|---|
| Visible graphical content | PASS |
| Functional graphical rendering | PASS |
| Complete pixel matrix verification | Pending |
| Systematic orientation verification | Pending |
| Animated position indicator | Pending |
| Runtime counter | Pending |
| Repeated refresh stability | Pending |

#### Conclusion

The first visible graphical output milestone was achieved.

The complete original graphical acceptance test remains open.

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

A systematic test of all 30,720 pixel positions remains pending.

---

### LCD-005 – Contrast Adjustment

**Status:** PARTIAL<br>
**Evidence:** MEASURED / OBSERVED

| Verification objective | Result |
|---|---|
| Identify negative supply source | PASS |
| Identify contrast input | PASS |
| Establish adjustable contrast | PASS |
| Establish readable operating point | PASS |
| Measure all intermediate bias voltages | Pending |
| Establish permissible operating range | Pending |
| Evaluate temperature dependency | Pending |
| Evaluate backlight interaction | Pending |

The functional operating point was established at approximately
−12.4 V on CN1 pin 4.

Detailed experimental results are recorded in CONTRAST-003
and CONTRAST-004.

---

### LCD-006 – Refresh Performance

**Status:** PENDING

| Parameter | Result |
|---|---|
| Single framebuffer transfer time | Pending |
| Maximum stable refresh rate | Pending |
| Partial update performance | Pending |
| CPU utilization | Pending |
| Graphical corruption under repeated updates | Pending |

The required full-screen graphics memory size is:

$$
\frac{240 \times 128}{8} = 3840\ bytes
$$

Future testing will establish the achievable transfer rate
using the current parallel hardware interface.

---

### LCD-007 – Controller Status Register Verification

**Status:** PASS<br>
**Firmware revision:** V0.0.7<br>
**Evidence:** LOGGED

#### Objective

Verify bidirectional communication through physical readback
of the Toshiba T6963CFG status register.

#### Recorded Status

```text
HEX     = 0xA3
BINARY  = 10100011

STA0 = 1
STA1 = 1
```

Additional recorded status values:

| Hexadecimal | Binary | STA0 | STA1 |
|---|---|---:|---:|
| 0x23 | 00100011 | 1 | 1 |
| 0xA3 | 10100011 | 1 | 1 |
| 0x2B | 00101011 | 1 | 1 |

#### Repeated Status Scan

```text
01 | 0x23 | 00100011
02 | 0x23 | 00100011
03 | 0x23 | 00100011
04 | 0x23 | 00100011
05 | 0xA3 | 10100011
06 | 0xA3 | 10100011
07 | 0xA3 | 10100011
08 | 0xA3 | 10100011
09 | 0xA3 | 10100011
10 | 0x23 | 00100011
11 | 0x23 | 00100011
12 | 0x23 | 00100011
13 | 0x23 | 00100011
14 | 0xA3 | 10100011
15 | 0xA3 | 10100011
16 | 0xA3 | 10100011
17 | 0xA3 | 10100011
18 | 0x23 | 00100011
19 | 0x23 | 00100011
20 | 0x23 | 00100011
```

#### Summary

| Parameter | Result |
|---|---:|
| Total reads | 20 |
| Controller ready | 20 |
| All LOW | 0 |
| All HIGH | 0 |
| Other | 0 |
| Readiness detection | 100% |

#### Conclusion

All twenty recorded status reads reported command and
data readiness.

The changing status values provide additional evidence of
active controller communication.

---

### LCD-008 – Display RAM Write/Read Verification

**Status:** PASS<br>
**Firmware revision:** V0.0.7<br>
**Evidence:** LOGGED

#### Objective

Verify data integrity during bidirectional communication
between the ESP32 and display controller.

#### Test Configuration

| Parameter | Value |
|---|---|
| Start address | 0x0300 |
| End address | 0x030F |
| Test locations | 16 |
| Data width | 8 bits |
| Text home | 0x0000 |
| Graphics home | 0x0400 |
| Bytes per row | 30 |

#### Recorded Results

| Memory address | Written | Read | Result |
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

#### Original Diagnostic Summary

```text
PASS: 16 / 16
FAIL: 0 / 16
Final status: 0x2B

RAM TEST SUCCESSFUL
```

#### Pattern Coverage

| Pattern | Purpose |
|---|---|
| 0x00 | All bits LOW |
| 0xFF | All bits HIGH |
| 0xAA / 0x55 | Alternating bit patterns |
| 0x01–0x80 | Individual data bit verification |
| 0x0F / 0xF0 | Lower and upper nibble verification |
| 0x33 / 0xCC | Alternating bit pairs |

#### Conclusion

All sixteen transmitted values were successfully read back.

The test demonstrates functional operation of:

- All eight data bits
- Bidirectional bus direction changes
- Command transmission
- Address pointer configuration
- Memory write operations
- Memory read operations
- Chip enable control
- Read and write enable control

The test covers sixteen selected memory addresses.

A full 32 KiB SRAM integrity test remains outstanding.

---

### LCD-009 – Text Mode Verification

**Status:** PASS<br>
**Firmware revision:** V0.0.7<br>
**Evidence:** OBSERVED

#### Objective

Verify visible character rendering using the internal
character generator.

#### Configuration

| Parameter | Value |
|---|---|
| Controller | Toshiba T6963CFG |
| Character format | 8 × 8 |
| Character generator | Internal |
| Text columns | 30 |
| Text rows | 16 |
| Text memory | 480 bytes |
| Text home | 0x0000 |
| Contrast voltage | Approximately −12.4 V |

#### Results

- Visible text output established.
- Characters were readable.
- Manual contrast adjustment was functional.

#### Conclusion

Basic text rendering was successfully demonstrated.

Complete character set verification and individual character
position testing remain pending.

---

## 17. Stability and Endurance Testing

### STAB-001 – Power-Cycle Testing

**Status:** PENDING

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

- ESP32 software reset.
- ESP32 hardware reset.
- LCD controller reinitialization.
- Recovery of graphical output.
- Recovery of peripheral functionality.
- Recovery with the LCD remaining powered.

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
| CONTRAST-003 | Negative contrast investigation | PASS |
| CONTRAST-004 | Functional contrast adjustment | PASS |
| BACKLIGHT-001 | Onboard resistor network | PASS |
| BACKLIGHT-002 | Initial LED current characterization | PASS |
| BACKLIGHT-003 | Illumination uniformity | PARTIAL |
| BACKLIGHT-004 | Alternative supply through CN1 pin 19 | PASS |
| BACKLIGHT-005 | Extended external cable characterization | PASS |
| BACKLIGHT-006 | Integrated backlight operation | PASS |
| TEMP-001 | Sensor resistance | PASS |
| TEMP-002 | Thermal response | PASS |
| TEMP-003 | Temperature calibration | PENDING |
| TEMP-004 | ESP32 ADC interface | PENDING |
| TEMP-005 | Temperature-dependent contrast | PENDING |
| ESP-001 | Board verification | PARTIAL |
| ESP-002 | GPIO verification | PASS |
| ESP-003 | Passive interface verification | PARTIAL |
| ESP-004 | Integrated signal and wiring verification | PASS |
| FW-001 | Firmware compilation | PASS |
| FW-002 | Firmware upload | PASS |
| FW-003 | Serial commands | PARTIAL |
| LCD-001 | Hardware reset qualification | PARTIAL |
| LCD-002 | Controller initialization | PASS |
| LCD-003 | First graphical output and acceptance | PARTIAL |
| LCD-004 | Pixel addressing | PENDING |
| LCD-005 | Complete contrast characterization | PARTIAL |
| LCD-006 | Refresh performance | PENDING |
| LCD-007 | Controller status register | PASS |
| LCD-008 | Display RAM write/read | PASS |
| LCD-009 | Text mode verification | PASS |
| STAB-001 | Power-cycle testing | PENDING |
| STAB-002 | Reset recovery | PENDING |
| STAB-003 | Wireless communication | PENDING |
| STAB-004 | Continuous operation | PENDING |

---

## 19. Investigation Statistics

### 19.1 Current Test Statistics

| Classification | Count | Percentage |
|---|---:|---:|
| PASS | 30 | 57.69% |
| PARTIAL | 10 | 19.23% |
| OBSERVATION | 2 | 3.85% |
| INCONCLUSIVE | 1 | 1.92% |
| FAIL | 0 | 0.00% |
| PENDING | 9 | 17.31% |
| BLOCKED | 0 | 0.00% |
| **Total registered tests** | **52** | **100.00%** |

### 19.2 Investigation Progress

| Parameter | Value |
|---|---:|
| Total registered tests | 52 |
| Tests with recorded results | 43 |
| Tests without recorded results | 9 |
| Tests with PASS classification | 30 |
| Tests requiring additional verification | 11 |
| Recorded observations | 2 |
| Tests with recorded results as percentage of total | 82.69% |

Tests requiring additional verification include PARTIAL
and INCONCLUSIVE classifications.

The statistics describe the current test register.

They do not represent the overall project completion percentage.

### 19.3 Historical Comparison

| Classification | Initial baseline | Previous revision | Current investigation |
|---|---:|---:|---:|
| Total registered tests | 41 | 43 | 52 |
| PASS | 17 | 19 | 30 |
| PARTIAL | 4 | 4 | 10 |
| OBSERVATION | 2 | 2 | 2 |
| INCONCLUSIVE | 1 | 1 | 1 |
| FAIL | 0 | 0 | 0 |
| PENDING | 17 | 17 | 9 |
| BLOCKED | 0 | 0 | 0 |
| Tests with recorded results | 24 | 26 | 43 |

### 19.4 Test Distribution

```mermaid
pie showData
    title Hardware and Firmware Test Results
    "PASS" : 30
    "PARTIAL" : 10
    "OBSERVATION" : 2
    "INCONCLUSIVE" : 1
    "PENDING" : 9
```

### 19.5 Functional Milestones

| Milestone | Result |
|---|---|
| Hardware identification | Completed |
| Connector reconstruction | Completed for required functions |
| Logic supply | PASS |
| Negative voltage generation | PASS |
| ESP32 firmware compilation | PASS |
| ESP32 firmware upload | PASS |
| GPIO operation | PASS |
| Hardware reset function | PASS |
| Controller initialization | PASS |
| Status register readback | PASS |
| RAM write/read | PASS |
| Text rendering | PASS |
| Graphical rendering | PASS |
| Manual contrast control | PASS |
| LED backlight operation | PASS |
| Long-term operation | Pending |

The milestone table summarizes demonstrated functionality.

The consolidated test matrix additionally accounts for
outstanding qualification requirements.

---

## 20. Technical Findings

| ID | Finding | Priority | Status |
|---|---|---|---|
| FIND-001 | Unknown manufacturer-approved LCD bias range | High | Open |
| FIND-002 | Unresolved contrast measurement polarity discrepancy | High | Open |
| FIND-003 | Unknown original contrast control circuit | High | Open |
| FIND-004 | Uneven backlight illumination | Medium | Open |
| FIND-005 | Unknown maximum LED current | High | Open |
| FIND-006 | Unconfirmed temperature sensor model | Medium | Open |
| FIND-007 | Oscillator marking exceeds published comparison value | Medium | Open |
| FIND-008 | Unverified individual LM324 channels | Medium | Open |
| FIND-009 | ESP32 signal interface electrical qualification | High | Open |
| FIND-010 | Unverified controller communication | High | Resolved |
| FIND-011 | Unverified power sequencing | High | Open |
| FIND-012 | Unknown total operating current | Medium | Open |
| FIND-013 | Additional voltage losses within temporary backlight wiring | High | Open |
| FIND-014 | Unknown intended supply voltage for CN1 pin 19 | Medium | Open |
| FIND-015 | Unverified permanent backlight current limitation | High | Open |
| FIND-016 | Unknown actual power rating of R17 and R18 | Medium | Open |
| FIND-017 | Incorrect LCD D6 connection to ESP32 D35 | High | Resolved |
| FIND-018 | Missing visible display output | High | Resolved |
| FIND-019 | Original CN1 pin 20 function unknown | High | Resolved |
| FIND-020 | PlatformIO dependency installation stalled | Medium | Workaround applied |
| FIND-021 | Firmware upload interruption at 115200 baud | Medium | Workaround applied |

Findings represent technical uncertainties or observed development
problems.

An open finding does not automatically indicate a hardware defect.

### 20.1 Finding Summary

| Status | Count |
|---|---:|
| Open | 15 |
| Resolved | 4 |
| Workaround applied | 2 |
| **Total** | **21** |

### 20.2 Open Findings by Priority

| Priority | Open findings |
|---|---:|
| High | 8 |
| Medium | 7 |
| Low | 0 |
| **Total** | **15** |

### 20.3 Resolved Findings

| Finding | Resolution |
|---|---|
| FIND-010 | Successful status register and RAM readback |
| FIND-017 | Jumper corrected from D35 to D33 |
| FIND-018 | Negative contrast voltage established at approximately −12.4 V |
| FIND-019 | CN1 pin 20 identified as VEE |

### 20.4 Applied Workarounds

| Finding | Workaround |
|---|---|
| FIND-020 | Espressif32 platform pinned to version 6.12.0 |
| FIND-021 | Upload speed reduced to 57600 baud |

The workarounds established a functional development environment.

The original underlying software and communication problems
have not been conclusively isolated.

### 20.5 Backlight-Specific Findings

| Finding | Required investigation |
|---|---|
| FIND-004 | Investigate optical construction and LED current distribution |
| FIND-005 | Establish permissible LED operating current |
| FIND-013 | Measure voltage losses under reproducible wiring conditions |
| FIND-014 | Identify original CN1 pin 19 supply requirements |
| FIND-015 | Validate the final backlight current-limiting circuit |
| FIND-016 | Identify resistor manufacturer or verify applicable ratings |

---

## 21. Measurement Data Storage

Detailed measurement records are organized separately from
the consolidated investigation log.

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
- Hardware revision.
- Firmware revision.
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

### 21.3 Firmware Evidence

Future firmware verification records should additionally include:

- Firmware version.
- Git commit identifier.
- PlatformIO platform version.
- Framework version.
- Compiler version.
- Build output.
- Flash utilization.
- RAM utilization.
- Serial diagnostic output.
- Display photographs where applicable.
- Test duration.
- Error counters.

---

## 22. Future Test Record Template

The following template should be used for additional investigation
entries.

```markdown
### TEST-ID – Test Description

**Date:** YYYY-MM-DD<br>
**Status:** PENDING<br>
**Device:** DUT-001<br>
**Hardware revision:** Version<br>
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

---

## 23. Current Overall Assessment

### 23.1 Confirmed Hardware Findings

The investigation has established:

- Display and controller identification.
- Digital connector assignment.
- Logic supply connections.
- Internal negative voltage generation.
- LCD bias resistor network.
- Electrical response of the contrast control stage.
- Negative voltage output at CN1 pin 20.
- Functional manual contrast adjustment.
- LED backlight functionality.
- Original external backlight cable polarity.
- Onboard parallel backlight resistor network.
- Alternative positive backlight supply through CN1 pin 19.
- Temperature-dependent resistance.
- Positive temperature coefficient of the additional resistive component.
- ESP32 GPIO operation.
- Hardware reset operation.
- Bidirectional parallel communication.
- Controller status register access.
- Display RAM write and read operations.
- Visible text rendering.
- Visible graphical rendering.

### 23.2 Current Experimental Hardware Configuration

| Parameter | Configuration |
|---|---|
| Display module | Nely NT-G2401281A-FFSESW-NY |
| LCD controller | Toshiba T6963CFG |
| Resolution | 240 × 128 pixels |
| Host controller | ESP32 DevKit V1 |
| ESP32 supply | USB-C |
| LCD logic supply | External 5 V nominal |
| Negative voltage generation | Onboard cascaded converters |
| Contrast control | External adjustable circuit |
| Contrast trimmer | PR1 – 100 kΩ |
| Contrast fixed resistor | R2 – 10 kΩ |
| Contrast operating point | Approximately −12.4 V |
| Backlight supply | 5 V nominal |
| Backlight connection | Original external A/K cable |
| External backlight resistance | R1 – 10 Ω |
| Historical LED forward voltage | 3.60 V |
| Historical estimated LED current | 61 mA |
| Backlight brightness | Satisfactory for initial testing |
| Backlight uniformity | Uneven |
| CN1 pin 19 | Disconnected |
| CN1 pin 20 | Connected to contrast circuit |
| Temperature sensor | Disconnected |
| Data interface | Bidirectional 8-bit |
| Reset interface | External 2N2222A |
| Hardware schematic | V0.0.2 |
| Diagnostic firmware | V0.0.7 |
| Text output | Functional |
| Graphical output | Functional |
| Continuous operation | Unverified |

### 23.3 Root Cause of the Missing Display Output

During early development, the LCD remained visually blank
despite multiple firmware and wiring configurations.

The following investigation established the underlying problem.

```mermaid
flowchart TD
    A["Blank LCD"]
    B["Verify supply and reset"]
    C["Verify controller status"]
    D["Verify RAM readback"]
    E["Investigate contrast voltage"]
    F["Identify CN1 pin 20 as VEE"]
    G["Install external contrast circuit"]
    H["Adjust V0 to approximately -12.4 V"]
    I["Visible text and graphics"]

    A --> B
    B --> C
    C --> D
    D --> E
    E --> F
    F --> G
    G --> H
    H --> I
```

The successful controller status and RAM tests established
that communication was functional.

The display remained blank until a sufficient negative contrast
voltage was applied.

The primary cause of the missing visible display output was
insufficient LCD contrast voltage under the tested conditions.

### 23.4 Completed Development Milestones

- [x] Identify the recovered LCD module.
- [x] Identify the LCD controller.
- [x] Identify the external SRAM.
- [x] Reconstruct the main connector assignment.
- [x] Verify internal negative voltage generation.
- [x] Establish functional backlight operation.
- [x] Establish the ESP32 development environment.
- [x] Compile and upload diagnostic firmware.
- [x] Verify ESP32 GPIO operation.
- [x] Implement the hardware reset circuit.
- [x] Implement bidirectional communication.
- [x] Verify controller status register access.
- [x] Verify selected display memory addresses.
- [x] Identify the negative voltage output.
- [x] Establish adjustable LCD contrast.
- [x] Produce visible text output.
- [x] Produce visible graphical output.
- [x] Create the updated hardware schematic V0.0.2.

### 23.5 Outstanding Development Milestones

- [ ] Complete hardware photographic documentation.
- [ ] Complete measurement data consolidation.
- [ ] Complete perfboard layout.
- [ ] Assemble soldered perfboard prototype.
- [ ] Repeat all critical electrical measurements.
- [ ] Verify permanent backlight current limitation.
- [ ] Establish reliable power sequencing.
- [ ] Verify worst-case logic-level compatibility.
- [ ] Perform systematic pixel addressing tests.
- [ ] Perform complete SRAM integrity testing.
- [ ] Measure graphical refresh performance.
- [ ] Investigate PWM brightness control.
- [ ] Complete temperature sensor calibration.
- [ ] Investigate automatic contrast compensation.
- [ ] Verify long-term operating stability.
- [ ] Develop dedicated PCB.
- [ ] Qualify final hardware design.

### 23.6 Current Development Priority

The next hardware development stage is the construction of
a soldered perfboard prototype.

| Parameter | Specification |
|---|---|
| Board dimensions | 90 × 70 mm |
| Grid pitch | 2.54 mm |
| Columns | 31 |
| Rows | 26 |
| Main grid positions | 806 |
| Pad arrangement | Individual isolated pads |
| Design software | EasyEDA Pro |
| PCB document | 02-Perfboard-Prototype |

The soldered prototype is intended to improve:

- Mechanical stability.
- Electrical contact reliability.
- Measurement reproducibility.
- Firmware development conditions.
- Accessibility of electrical test points.

The existing breadboard prototype remains the functional
reference configuration.

### 23.7 Overall Hardware Condition

The recovered display module has demonstrated successful
standalone operation using the reconstructed ESP32 interface.

The LCD controller, selected display memory locations,
display driver stage and LCD panel have demonstrated functional
operation under the tested conditions.

No complete hardware failure was identified.

The remaining investigation focuses on electrical qualification,
performance, optical uniformity, temperature behavior and
long-term reliability.

---

## 24. Related Documentation

### Hardware Investigation

- [Hardware Analysis](hardware-analysis.md)
- [Component Identification](component-identification.md)
- [Connector Pinout](pinout.md)
- [Power Supply Analysis](power-supply.md)
- [Contrast Control](contrast-control.md)
- [Backlight Analysis](backlight.md)
- [Temperature Sensor](temperature-sensor.md)
- [ESP32 Integration](esp32-integration.md)

### Hardware Schematics

- [Hardware Test Setup V0.0.2 – PDF](../hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.pdf)
- [Hardware Test Setup V0.0.2 – PNG](../hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.png)

### Firmware

- [PlatformIO Configuration](../firmware/Nely_ESP32/platformio.ini)
- [GPIO Definitions](../firmware/Nely_ESP32/include/pins.h)
- [Diagnostic Firmware](../firmware/Nely_ESP32/src/main.cpp)

### Project Documentation

- [Project README](../README.md)
- [Project Changelog](../CHANGELOG.md)

---

**Investigation baseline:** 2026-12-26<br>
**Last updated:** 2027-01-01<br>
**Hardware revision:** V0.0.2<br>
**Firmware revision:** V0.0.7<br>
**Registered tests:** 52<br>
**Tests with recorded results:** 43<br>
**Passed tests:** 30<br>
**Open technical findings:** 15<br>
**Resolved technical findings:** 4<br>
**Applied workarounds:** 2<br>
**Current milestone:** Functional ESP32-controlled LCD prototype<br>
**Next hardware milestone:** Soldered perfboard prototype<br>
**Overall project status:** Active development