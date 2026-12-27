# Test Results and Investigation Log

## 1. Overview

This document provides a consolidated record of the hardware investigation, electrical measurements and functional verification of the Nely NT-G2401281A-FFSESW-NY graphical LCD module.

The investigation started on 26 December 2026.

All recorded results are based on the physical hardware sample available during the project.

The original host controller and manufacturer-specific electrical schematics were unavailable.

This document will be updated as additional hardware and firmware tests are performed.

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

## 5. Evidence Classification

| Classification | Description |
|---|---|
| MEASURED | Direct physical measurement |
| OBSERVED | Visual or functional observation |
| CALCULATED | Mathematically derived from measured values |
| DOCUMENTED | Manufacturer component specification |
| INFERRED | Technical interpretation supported by available evidence |
| HYPOTHESIS | Proposed explanation requiring verification |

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

Repeated tests should retain the original test identifier and include an additional run number or revision where appropriate.

---

# 7. Hardware Identification

## HW-001 – Display Identification

**Date:** 2026-12-26

**Status:** PASS

**Evidence:** OBSERVED

### Objective

Identify the recovered LCD module through physical inspection.

### Results

| Parameter | Observation |
|---|---|
| Manufacturer | Nely Tech |
| Model | NT-G2401281A-FFSESW-NY |
| Date marking | 201407A |
| Display type | Monochrome graphical LCD |
| Main connector | CN1 |
| Secondary connector footprint | CN2 |
| Populated connector contacts | 18 |

### Conclusion

The display module was successfully identified using the original PCB identification label.

---

## HW-002 – Integrated Circuit Identification

**Date:** 2026-12-26

**Status:** PARTIAL

**Evidence:** OBSERVED / DOCUMENTED

### Objective

Identify the major electronic components installed on the PCB.

### Results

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

### Conclusion

The major functional components were identified.

The exact transistor variant and voltage converter revisions remain unconfirmed.

---

## HW-003 – Oscillator Marking Investigation

**Date:** 2026-12-26

**Status:** OBSERVATION

**Evidence:** OBSERVED / DOCUMENTED

### Results

| Parameter | Value |
|---|---:|
| Frequency reference marking | 6.00M |
| Indicated nominal frequency | 6.00 MHz |
| Published controller maximum | 5.50 MHz |
| Calculated difference | 0.50 MHz |
| Relative difference | 9.09% |

### Conclusion

The installed frequency reference carries a marking above the maximum oscillator frequency specified in the available controller datasheet.

The actual operating frequency has not been measured.

No modification has been performed.

### Follow-up

- Measure the operating frequency.
- Verify the oscillator circuit.
- Investigate potential timing implications.

---

# 8. Connector and Continuity Verification

## CON-001 – Logic Ground Identification

**Date:** 2026-12-26

**Status:** PASS

**Equipment:** EQ-001

**Evidence:** MEASURED

### Measurement

| Source | Destination | Resistance |
|---|---|---:|
| U11 pin 14 | CN1 pin 2 | 0.1 Ω |

### Conclusion

CN1 pin 2 is connected to logic ground.

---

## CON-002 – Positive Supply Identification

**Date:** 2026-12-26

**Status:** PASS

**Equipment:** EQ-001

**Evidence:** MEASURED

### Measurement

| Source | Destination | Resistance |
|---|---|---:|
| U11 pin 28 | CN1 pin 3 | 0.1 Ω |

### Conclusion

CN1 pin 3 is connected to the positive logic supply.

---

## CON-003 – Frame Ground Identification

**Date:** 2026-12-26

**Status:** PASS

**Evidence:** MEASURED

### Measurements

| Source | Destination | Resistance |
|---|---|---:|
| CN1 pin 1 | Metal frame | 0.1 Ω |
| CN1 pin 1 | CN1 pin 2 | >200 Ω |
| CN1 pin 2 | CN1 pin 3 | >200 Ω |

### Conclusion

CN1 pin 1 is connected to the metal display frame.

No direct low-resistance connection between frame ground and logic ground was identified.

No low-resistance short circuit between the positive supply and ground was detected.

---

## CON-004 – Control Signal Verification

**Date:** 2026-12-26

**Status:** PASS

**Evidence:** MEASURED

### Measurements

| CN1 Pin | Signal | U10 Pin | Result |
|---:|---|---:|---|
| 5 | /WR | 18 | 0.1 Ω |
| 6 | /RD | 19 | 0.1 Ω |
| 7 | /CE | 20 | Continuity confirmed |
| 8 | C/D | 21 | Continuity confirmed |
| 9 | /RESET | 2 | 0.2 Ω |

### Conclusion

The control signal assignments were verified through continuity measurements at the controller terminals and associated PCB vias.

Functional communication remains pending.

---

## CON-005 – Parallel Data Bus Verification

**Date:** 2026-12-26

**Status:** PASS

**Evidence:** MEASURED

### Measurements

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

### Conclusion

All eight parallel data lines were successfully traced.

No deviation from the reconstructed data bus order was identified.

---

## CON-006 – Font Selection Verification

**Date:** 2026-12-26

**Status:** PASS

**Evidence:** MEASURED / DOCUMENTED

### Measurements

| Signal | Controller pin | Connection |
|---|---:|---|
| FS0 | U10 pin 8 | Logic ground |
| FS1 | U10 pin 9 | CN1 pin 18 |

### Resulting Configuration

| CN1 Pin 18 | Character format |
|---|---|
| LOW | 8 × 8 |
| HIGH | 6 × 8 |

### Conclusion

The external font selection input was identified.

The intended initial operating mode is 8 × 8.

---

## CON-007 – Secondary Connector Verification

**Date:** 2026-12-26

**Status:** PARTIAL

**Evidence:** MEASURED

### Measurements

| CN1 | CN2 | Result |
|---:|---:|---|
| Pin 2 | Pin 2 | Continuity confirmed |
| Pin 3 | Pin 3 | Continuity confirmed |
| Pin 4 | Pin 4 | Continuity confirmed |

### Conclusion

Partial electrical equivalence between CN1 and CN2 has been verified.

The remaining connections have not been individually tested.

---

# 9. Power Supply Investigation

## PSU-001 – External Supply Verification

**Date:** 2026-12-26

**Status:** PASS

**Equipment:** EQ-001, EQ-003

**Evidence:** MEASURED

### Measurements

| Output | Observed voltage |
|---|---:|
| 3.3 V output | Approximately 3.3 V |
| 5 V output | Approximately 5 V |

### Conclusion

Both output voltages were available for experimental testing.

Supply ripple, transient response and current capability remain uncharacterized.

---

## PSU-002 – Voltage Converter Connectivity

**Date:** 2026-12-26

**Status:** PASS

**Evidence:** MEASURED

### Measurements

| Source | Destination | Result |
|---|---|---|
| U6 pin 8 | CN1 pin 3 | Continuity |
| U6 pin 3 | CN1 pin 2 | Continuity |
| U7 pin 8 | CN1 pin 3 | Continuity |
| U7 pin 3 | U6 pin 5 | Continuity |
| U7 pin 5 | Q1 single terminal | Continuity |

### Conclusion

The physical connections are consistent with a cascaded negative voltage converter configuration.

---

## PSU-003 – Negative Voltage Generation

**Date:** 2026-12-26

**Status:** PASS

**Evidence:** MEASURED / CALCULATED

### Objective

Verify the operation of both internal voltage inverters.

### Measurement Results

| Measurement point | Expected | Measured |
|---|---:|---:|
| CN1 pin 3 | +5 V | Approximately +5 V |
| U6 pin 5 | −5 V | Approximately −5 V |
| U7 pin 5 | −15 V | −14.8 V |

### Calculated Results

| Parameter | Value |
|---|---:|
| First-stage effective input | Approximately 5 V |
| Second-stage effective input | Approximately 10 V |
| Maximum measured rail difference | Approximately 19.8 V |

### Conclusion

Both internal voltage converters demonstrated the expected negative voltage generation.

An additional external negative voltage generator was unnecessary for this test.

---

## PSU-004 – Converter Response Under Load

**Date:** 2026-12-26

**Status:** OBSERVATION

**Evidence:** MEASURED

### Measurements

| Contrast configuration | U7 output |
|---|---:|
| Floating input | −14.8 V |
| 100 kΩ pull-down | −13.8 V |

### Conclusion

The magnitude of the negative supply decreased by approximately 1 V after changing the contrast input configuration.

The total converter output current was not measured.

The cause of the voltage change requires additional characterization.

---

# 10. LCD Bias Network

## BIAS-001 – Resistor Identification

**Date:** 2026-12-26

**Status:** PASS

**Evidence:** OBSERVED / MEASURED

### Results

| Component | Marking | Nominal resistance |
|---|---|---:|
| R1 | 222 | 2.2 kΩ |
| R2 | 222 | 2.2 kΩ |
| R3 | 183 | 18 kΩ |
| R4 | 222 | 2.2 kΩ |
| R5 | 222 | 2.2 kΩ |
| R6 | 0 | 0 Ω |
| R7 | 222 | 2.2 kΩ |

### Resistance Measurements

| Measurement | Result |
|---|---:|
| Main resistor chain R1–R6 | 26.8 kΩ |
| R7 | 2.19 kΩ |

### Conclusion

The measured total resistance matches the calculated nominal resistance of the main bias resistor network.

---

## BIAS-002 – Operational Amplifier Supply Verification

**Date:** 2026-12-26

**Status:** PASS

**Evidence:** MEASURED

### Measurements

| Source | Destination | Result |
|---|---|---|
| U9 pin 4 | CN1 pin 3 | Continuity |
| U9 pin 11 | R6 | Continuity |
| R1 right terminal | CN1 pin 3 | Continuity |
| R6 | Q1 upper-right terminal | Continuity |

### Conclusion

The positive supply and controlled negative supply connections of the LM324 were identified.

Individual amplifier channel connections and output voltages remain pending.

---

## BIAS-003 – Transistor Junction Verification

**Date:** 2026-12-26

**Status:** PARTIAL

**Equipment:** EQ-001

**Evidence:** MEASURED / INFERRED

### Test Conditions

- Display disconnected from power supply
- Multimeter configured for diode testing
- Q1 installed on the PCB
- External control input disconnected

### Measurement Results

| Positive probe | Negative probe | Reading |
|---|---|---:|
| Lower right | Upper right | OL |
| Lower right | Left | OL |
| Upper right | Lower right | 0.686 V |
| Left | Lower right | 0.685 V |
| Left | Upper right | 1.901 V |
| Upper right | Left | OL |

### Conclusion

The two measured junction voltages support the hypothesis that Q1 is a PNP transistor.

The Y2 package marking is consistent with an SS8550 candidate.

Exact transistor identification remains pending.

---

# 11. Contrast Control Investigation

## CONTRAST-001 – Floating Input Test

**Date:** 2026-12-26

**Status:** INCONCLUSIVE

**Evidence:** MEASURED / CALCULATED

### Test Configuration

| Parameter | Configuration |
|---|---|
| Logic supply | 5 V |
| CN1 pin 4 | Floating |
| ESP32 | Disconnected |
| Controller initialization | Not performed |

### Measurements

| Measurement point | Voltage |
|---|---:|
| CN1 pin 4 | +3.2 to +3.4 V |
| Q1 probable base | +3.80 V |
| Q1 probable emitter | +4.85 V |
| Q1 probable collector | −14.80 V |
| R6 | +4.84 to +4.85 V |

### Calculated Results

| Parameter | Value |
|---|---:|
| Bias resistor network voltage | Approximately 0.15 V |
| Estimated divider current | Approximately 5.60 µA |

### Measurement Discrepancy

The sequential voltage measurements indicate an emitter-to-base voltage of approximately +1.05 V.

A direct measurement returned approximately −0.99 V.

The discrepancy remains unresolved.

### Conclusion

The negative supply was operational.

The externally floating contrast input did not establish a verified LCD operating condition.

---

## CONTRAST-002 – External 100 kΩ Pull-Down

**Date:** 2026-12-26

**Status:** PASS

**Evidence:** MEASURED / CALCULATED

### Objective

Determine whether an external resistor connected between CN1 pin 4 and logic ground affects the internal bias circuitry.

### Test Configuration

| Parameter | Configuration |
|---|---|
| External resistor | 100 kΩ |
| Connection | CN1 pin 4 to CN1 pin 2 |
| Logic supply | 5 V nominal |
| Controller initialization | Not performed |

### Measurement Results

| Measurement point | Voltage |
|---|---:|
| CN1 pin 4 | +0.14 V |
| R7 left terminal | +0.15 V |
| R6 | +0.73 V |
| U7 pin 5 | −13.80 V |

### Calculated Results

| Parameter | Value |
|---|---:|
| Emitter-to-base voltage | 0.58 V |
| Bias resistor network voltage | 4.27 V |
| External resistor current | 1.40 µA |
| Estimated divider current | 159.33 µA |

### Observed Behavior

- The bias network voltage increased.
- The negative converter output magnitude decreased.
- The display remained visually blank.
- The LCD controller was not initialized.

### Conclusion

The external contrast input influences the internal bias circuitry.

The scope of this successful test is limited to the electrical response.

Functional contrast adjustment remains unverified.

---

# 12. LED Backlight Investigation

## BACKLIGHT-001 – Onboard Resistor Network

**Date:** 2026-12-26

**Status:** PASS

**Evidence:** MEASURED / CALCULATED

### Resistance Measurements

| Measurement | Result |
|---|---:|
| R17 left → A | 7.5 Ω |
| R17 right → A | 0.1 Ω |
| R18 left → A | 7.5 Ω |
| R18 right → A | 0.1 Ω |
| CN1 pin 19 → A | 7.7 Ω |
| CN1 pin 19 → K | >200 Ω |
| CN1 pin 20 → K | >200 Ω |

### Operating Measurements

| Measurement | Result |
|---|---:|
| Voltage across R17 | 0 V indicated |
| Voltage across R18 | 0 V indicated |

### Conclusion

The two nominal 15 Ω resistors form a parallel resistor network with an equivalent resistance of 7.5 Ω.

No measurable voltage drop was detected across the onboard resistors during external cable operation.

---

## BACKLIGHT-002 – LED Current Characterization

**Date:** 2026-12-26

**Status:** PASS

**Evidence:** MEASURED / CALCULATED

### Measurement Results

| External resistor | LED voltage | Calculated current |
|---:|---:|---:|
| 1,000 Ω | Not recorded | Not calculated |
| 660 Ω | Not recorded | Not calculated |
| 330 Ω | 2.66 V | 7.09 mA |
| 220 Ω | 2.72 V | 10.36 mA |
| 100 Ω | 2.84 V | 21.60 mA |

### Experimental Operating Point

| Parameter | Value |
|---|---:|
| External supply | 5 V nominal |
| Series resistor | 100 Ω |
| LED voltage | 2.84 V |
| Calculated current | 21.60 mA |
| LED power | 61.34 mW |
| Resistor dissipation | 46.66 mW |
| Total power | 108.00 mW |

### Conclusion

The backlight was successfully operated using external current limitation.

The selected experimental operating point provides sufficient brightness for further bench testing.

The manufacturer's rated continuous operating current remains unknown.

---

## BACKLIGHT-003 – Illumination Uniformity

**Date:** 2026-12-26

**Status:** PARTIAL

**Evidence:** OBSERVED / MEASURED

### Visual Observation

One side of the display exhibited significantly higher brightness than the opposite side.

### Voltage Measurements

| Measurement point | Voltage |
|---|---:|
| Brighter side – upper terminal | 0 V |
| Brighter side – lower terminal | 2.8 V |
| Dimmer side – upper terminal | 2.8 V |
| Dimmer side – lower terminal | 0 V |

### Continuity Measurements

| Connection | Resistance |
|---|---:|
| Brighter upper → Dimmer lower | 0.3 Ω |
| Brighter lower → Dimmer upper | 0.3 Ω |

### Conclusion

The corresponding terminals on both sides are electrically connected.

The uneven illumination remains unresolved.

Potential causes include:

- Unequal LED current distribution
- LED aging
- Partial LED failure
- Optical light-guide characteristics
- Operation below the intended nominal current

No individual cause has been confirmed.

---

# 13. Temperature Sensor Investigation

## TEMP-001 – Initial Resistance Measurement

**Date:** 2026-12-26

**Status:** PASS

**Evidence:** MEASURED

### Measurement Results

| Parameter | Result |
|---|---:|
| Initial resistance | Approximately 1.92 kΩ |
| Ambient temperature | Not recorded |
| External supply | Disconnected |

### Conclusion

The additional cable pair provides access to a resistive component.

Its resistance is consistent with several resistive temperature sensor families.

---

## TEMP-002 – Thermal Response

**Date:** 2026-12-26

**Status:** PASS

**Evidence:** OBSERVED / MEASURED

### Procedure

The encapsulated component was warmed through finger contact while monitoring its electrical resistance.

### Results

| Parameter | Observation |
|---|---|
| Initial resistance | Approximately 1.92 kΩ |
| Response to warming | Increasing resistance |
| Temperature coefficient | Positive |
| Maximum measured resistance | Not recorded |
| Reference temperature | Not recorded |

### Conclusion

A positive temperature-dependent resistance response was observed.

The component is consistent with a PTC temperature sensor.

The KTY81/210 and KTY81/220 remain possible identification candidates.

---

## TEMP-003 – Temperature Calibration

**Status:** PENDING

### Planned Measurements

| Temperature | Reference resistance | Actual resistance |
|---:|---:|---|
| 10 °C | 1,772 Ω | Pending |
| 20 °C | 1,922 Ω | Pending |
| 25 °C | 2,000 Ω | Pending |
| 30 °C | 2,080 Ω | Pending |
| 40 °C | 2,245 Ω | Pending |

### Acceptance Criteria

- Independently measured reference temperature
- Stable sensor temperature
- Repeatable resistance readings
- Documented temperature coefficient
- Comparison with candidate sensor characteristics

---

# 14. ESP32 Hardware Verification

## ESP-001 – Development Board Identification

**Status:** PENDING

### Planned Verification

- Exact ESP32 module identification
- USB controller identification
- Flash memory capacity
- Available GPIOs
- Board revision
- USB communication

---

## ESP-002 – GPIO Output Verification

**Status:** PENDING

### Test Conditions

The LCD module and external level converters must remain disconnected.

The ESP32 will be powered through USB-C.

### Measurement Table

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

### Acceptance Criteria

- All twelve GPIOs respond individually.
- Output voltage levels are consistent with ESP32 specifications.
- No unexpected reset occurs.
- Serial communication remains functional.

---

## ESP-003 – Level Converter Verification

**Status:** PENDING

### Planned Verification

- Direction selection
- Output enable configuration
- Input logic levels
- Output logic levels
- Individual signal propagation
- Startup behavior
- Power sequencing
- Backfeeding prevention

---

# 15. Firmware Verification

## FW-001 – Firmware Compilation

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

### Acceptance Criteria

- Successful target compilation
- No unresolved dependencies
- No critical compiler warnings
- Valid ESP32 firmware binary

---

## FW-002 – Firmware Upload

**Status:** PENDING

### Acceptance Criteria

- Successful USB communication
- Successful firmware upload
- Successful firmware verification
- Successful ESP32 startup
- Functional serial diagnostic interface

---

## FW-003 – Serial Command Verification

**Status:** PENDING

| Command | Expected behavior | Result |
|---|---|---|
| p | Sequential GPIO test | Pending |
| t | Display initialization | Pending |
| r | Display reinitialization | Pending |

Serial diagnostics alone cannot establish successful display communication.

---

# 16. LCD Functional Verification

## LCD-001 – Hardware Reset

**Status:** PENDING

### Acceptance Criteria

- Defined reset signal during startup
- Valid active-LOW reset pulse
- Correct logic voltage levels
- Verified reset release

---

## LCD-002 – Controller Initialization

**Status:** PENDING

### Planned Verification

- Controller reset
- Graphics home address
- Graphics area configuration
- Display mode configuration
- Graphics memory initialization
- Display activation

### Acceptance Criteria

A reproducible controller response must be established through physical display behavior or suitable bus instrumentation.

---

## LCD-003 – First Graphical Output

**Status:** PENDING

### Planned Test Pattern

- Full-screen border
- Display identification text
- Resolution information
- Animated position indicator
- Runtime counter
- Checkerboard pattern

### Acceptance Criteria

- Visible graphical content
- Correct orientation
- Stable image
- Repeatable updates
- Correct screen dimensions

---

## LCD-004 – Pixel Addressing

**Status:** PENDING

| Test pattern | Expected result | Actual result |
|---|---|---|
| Full white | Uniform background | Pending |
| Full black | Uniform active pixels | Pending |
| Horizontal lines | Correct row addressing | Pending |
| Vertical lines | Correct column addressing | Pending |
| Checkerboard | Correct alternating pixels | Pending |
| Single pixel | Correct coordinate mapping | Pending |
| Screen border | Complete display area | Pending |

---

## LCD-005 – Contrast Adjustment

**Status:** PENDING

### Planned Verification

- Determine the visible contrast range.
- Establish the required LCD bias voltage.
- Measure all intermediate bias voltages.
- Verify the control input response.
- Establish a reliable operating point.
- Evaluate temperature dependency.

---

## LCD-006 – Refresh Performance

**Status:** PENDING

### Planned Measurements

| Parameter | Result |
|---|---|
| Single framebuffer transfer time | Pending |
| Maximum stable refresh rate | Pending |
| Partial update performance | Pending |
| CPU utilization | Pending |
| Graphical corruption | Pending |

---

# 17. Stability and Endurance Testing

## STAB-001 – Power-Cycle Testing

**Status:** PENDING

### Planned Procedure

Perform repeated controlled power cycles after validating the startup and shutdown sequence.

| Parameter | Target |
|---|---:|
| Initial power cycles | 10 |
| Extended power cycles | 100 |
| Expected initialization success rate | 100% |

Record all failed initializations, unexpected resets and graphical anomalies.

---

## STAB-002 – ESP32 Reset Recovery

**Status:** PENDING

### Planned Verification

- Software reset
- Hardware reset
- Display reinitialization
- Recovery of graphical output
- Recovery of peripheral functionality

---

## STAB-003 – Wireless Communication

**Status:** PENDING

### Planned Verification

- Wi-Fi connection
- Wi-Fi reconnection
- Display updates during network activity
- MQTT communication
- Supply voltage stability
- Graphical integrity

---

## STAB-004 – Continuous Operation

**Status:** PENDING

### Planned Test Duration

| Stage | Duration |
|---|---:|
| Initial observation | 15 minutes |
| Short-term operation | 1 hour |
| Extended operation | 6 hours |
| Endurance test | 24 hours |
| Optional long-term test | 7 days |

Extended testing will begin after electrical and functional operating conditions have been validated.

### Parameters to Monitor

- Supply voltage
- Negative converter output
- LCD bias voltage
- Backlight current
- Overall power consumption
- Component temperature
- Display temperature
- ESP32 runtime
- Available heap memory
- Unexpected resets
- Communication failures
- Graphical corruption
- Contrast stability

### Acceptance Criteria

- No unexpected resets
- No uncontrolled bias voltage changes
- No visible graphical corruption
- No abnormal component heating
- Stable supply voltages
- Repeatable display operation

---

# 18. Consolidated Test Matrix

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
| BACKLIGHT-002 | LED current characterization | PASS |
| BACKLIGHT-003 | Illumination uniformity | PARTIAL |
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

## 19. Initial Test Statistics

| Classification | Count |
|---|---:|
| Total registered tests | 41 |
| PASS | 17 |
| PARTIAL | 4 |
| OBSERVATION | 2 |
| INCONCLUSIVE | 1 |
| FAIL | 0 |
| PENDING | 17 |
| BLOCKED | 0 |

These statistics represent the initial investigation baseline.

A successful electrical verification does not establish complete functional operation of the display module.

## 20. Outstanding Technical Findings

| ID | Finding | Priority | Status |
|---|---|---|---|
| FIND-001 | Unknown nominal LCD bias voltage | High | Open |
| FIND-002 | Unresolved contrast input polarity discrepancy | High | Open |
| FIND-003 | Unknown original contrast control circuit | High | Open |
| FIND-004 | Uneven backlight illumination | Medium | Open |
| FIND-005 | Unknown maximum LED current | High | Open |
| FIND-006 | Unconfirmed temperature sensor model | Medium | Open |
| FIND-007 | Oscillator marking exceeds published specification | Medium | Open |
| FIND-008 | Unverified individual LM324 channels | Medium | Open |
| FIND-009 | Unverified ESP32 signal interface | High | Open |
| FIND-010 | Unverified controller communication | High | Open |
| FIND-011 | Unverified power sequencing | High | Open |
| FIND-012 | Unknown total operating current | Medium | Open |

Findings represent technical uncertainties requiring additional investigation.

An open finding does not automatically indicate a hardware defect.

## 21. Measurement Data Storage

Detailed measurement records will be maintained separately in CSV format.

| Directory | Contents |
|---|---|
| measurements/continuity/ | Connector and PCB continuity measurements |
| measurements/voltage/ | Supply and control voltage measurements |
| measurements/resistance/ | Component resistance measurements |
| measurements/current/ | Measured and calculated current values |
| images/pcb/ | PCB overview photographs |
| images/components/ | Component identification photographs |
| images/display/ | Display and illumination photographs |
| images/test-setup/ | Experimental wiring and test equipment |
| tests/gpio/ | GPIO verification |
| tests/display/ | Graphical verification |
| tests/stability/ | Stability and endurance results |

Future records should reference the corresponding test identifier.

Calculated values must remain distinguishable from directly measured values.

## 22. Future Test Record Template

The following template should be used for additional investigation entries.

```markdown
## TEST-ID – Test Description

**Date:** YYYY-MM-DD

**Status:** PENDING

**Hardware revision:** DUT-001

**Firmware revision:** Commit SHA or version

**Equipment:** Equipment identifiers

### Objective

Describe the purpose of the test.

### Test Configuration

Document the complete electrical and software configuration.

### Procedure

1. First step
2. Second step
3. Third step

### Expected Results

Define the expected behavior and acceptance criteria.

### Actual Results

Record the observed behavior and measured values.

### Evidence

Reference measurement files, photographs and logs.

### Analysis

Explain the technical interpretation.

### Conclusion

Document whether the objective was achieved.

### Follow-up

List any remaining investigations.
```

## 23. Current Overall Assessment

The initial hardware investigation has established:

- Display and controller identification
- Digital connector assignment
- Logic supply connections
- Internal negative voltage generation
- LCD bias resistor network
- Electrical response of the contrast control stage
- LED backlight functionality
- Temperature-dependent resistance

The following major milestones remain outstanding:

- Verified ESP32 hardware interface
- Successful firmware compilation
- Successful controller initialization
- Visible graphical output
- Functional contrast adjustment
- Temperature calibration
- Long-term operating stability

No conclusive evidence of a complete hardware failure has been identified.

The functional condition of the LCD panel, controller, display memory and individual LCD drivers remains unverified until graphical communication has been established.

## 24. Related Documentation

- [Hardware Analysis](hardware-analysis.md)
- [Component Identification](component-identification.md)
- [Connector Pinout](pinout.md)
- [Power Supply Analysis](power-supply.md)
- [Contrast Control](contrast-control.md)
- [Backlight Analysis](backlight.md)
- [Temperature Sensor](temperature-sensor.md)
- [ESP32 Integration](esp32-integration.md)

---

Investigation baseline: December 2026

Current milestone: ESP32 hardware integration and first graphical display output.

Overall project status: Active development.