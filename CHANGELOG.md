# Changelog

All notable changes to the ESP32-Nely-240x128-T6963C project
will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

Future firmware releases will follow [Semantic Versioning](https://semver.org/).

## [Unreleased]

### Bench milestone · firmware 0.0.7

- Document the bidirectional interface, CN1.20 negative output and revised contrast wiring.
- Record 20/20 ready samples, 16/16 RAM comparisons and successful visual tests in [the bench report](docs/bench-0.0.7.md).

## Earlier investigation notes

### Added

#### Hardware Investigation

- Identified the Nely NT-G2401281A-FFSESW-NY graphical LCD module.
- Identified the Toshiba T6963CFG LCD controller.
- Identified five AVANT SDN8080G LCD driver ICs.
- Identified the Lyontek LY62256SL-70LL static RAM.
- Identified two JRC 7660 voltage converters.
- Identified the LM324 quad operational amplifier.
- Identified a probable SS8550 PNP transistor through SMD markings and junction measurements.
- Documented populated and unpopulated PCB components.
- Established the initial hardware investigation methodology.
- Documented the original PCB date marking.
- Investigated the installed 6.00 MHz frequency reference.
- Documented the discrepancy between the oscillator marking and the controller specification used for comparison.

#### Connector Reconstruction

- Reconstructed the primary CN1 connector pin assignment.
- Verified all eight parallel data lines.
- Verified the digital control signals.
- Verified hardware reset connectivity.
- Verified logic supply and ground connections.
- Identified the separate frame ground connection.
- Verified font selection connectivity.
- Partially verified the alternative CN2 connector footprint.
- Documented PCB continuity test points.
- Identified the original 18-contact connector configuration.
- Identified the unpopulated CN1 pin 19 and pin 20 positions.
- Verified CN1 pin 19 as an alternative positive backlight supply connection.
- Documented the unresolved function of CN1 pin 20.

#### Power Supply

- Verified operation with an external 5 V logic supply.
- Reconstructed the cascaded negative voltage generation circuitry.
- Verified approximately −5 V at the first inverter output.
- Verified −14.8 V at the second inverter output.
- Documented the theoretical voltage conversion architecture.
- Identified the effective supply voltage of the second converter.
- Investigated negative supply response under changing load conditions.
- Documented potential power sequencing requirements.
- Investigated voltage losses within temporary electrical connections.
- Documented additional resistance within the experimental supply and return paths.

#### LCD Bias and Contrast Control

- Identified the external contrast control input at CN1 pin 4.
- Reconstructed the transistor-based bias control signal path.
- Verified the 2.19 kΩ base resistor.
- Verified the 26.8 kΩ LCD bias resistor network.
- Identified the controlled lower supply connection of the LM324.
- Performed semiconductor junction measurements.
- Recorded the floating contrast input operating condition.
- Performed a controlled 100 kΩ pull-down experiment.
- Verified an increase in bias network voltage from approximately 0.15 V to 4.27 V.
- Recorded the negative converter output change from −14.8 V to −13.8 V.
- Calculated the approximate bias divider current.
- Documented the unresolved floating-input voltage discrepancy.
- Distinguished electrical contrast control response from functional LCD contrast adjustment.

#### LED Backlight – Initial Investigation

- Identified the external LED backlight cable pair.
- Verified LED anode and cathode connections.
- Identified two parallel 15 Ω onboard resistors.
- Verified the equivalent resistance of 7.5 Ω.
- Investigated the active current path.
- Verified external current-limited backlight operation.
- Recorded LED forward voltage characteristics.
- Calculated experimental LED operating currents.
- Established an initial experimental baseline of approximately 21.6 mA.
- Investigated uneven illumination.
- Verified electrical continuity between opposite backlight terminals.
- Documented the mirrored polarity of opposite-side connection points.
- Verified that the onboard resistor network remains inactive during operation through the original A/K cable.

#### LED Backlight – Onboard Resistor Identification

- Identified R17 and R18 through the SMD marking `150`.
- Measured approximate component dimensions of 3.0 × 1.6 mm.
- Identified the probable 1206 resistor package.
- Documented the parallel resistor configuration.
- Calculated the theoretical combined resistance.
- Evaluated hypothetical resistor power dissipation.
- Investigated possible original design considerations.
- Documented the uncertainty regarding actual resistor power ratings.
- Evaluated possible operating conditions with a nominal 5 V supply.
- Distinguished theoretical resistor power capability from permissible LED operating current.

#### LED Backlight – Alternative CN1 Supply

- Added BACKLIGHT-004.
- Verified electrical operation through CN1 pin 19.
- Verified the active current path through R17 and R18.
- Confirmed matching voltage drops across both onboard resistors.
- Calculated individual resistor branch currents.
- Calculated the combined backlight current through the onboard resistor network.
- Tested additional external resistance values of 100 Ω, 70 Ω and 50 Ω.
- Recorded supply voltage, anode voltage and cathode voltage.
- Investigated the electrical behavior of the alternative supply configuration.
- Verified operation with CN1 pin 20 disconnected.
- Documented variations between repeated current measurements.
- Identified insufficient measurement reproducibility within the temporary test assembly.
- Documented the remaining uncertainty regarding direct 5 V operation through CN1 pin 19.

#### LED Backlight – Extended External Cable Investigation

- Added BACKLIGHT-005.
- Extended testing through the original external A/K cable.
- Tested external series resistance values of 50 Ω, 40 Ω, 30 Ω, 20 Ω and 10 Ω.
- Introduced current calculation using directly measured resistor voltage drops.
- Recorded an LED forward voltage of 3.38 V with 20 Ω external resistance.
- Calculated an LED current of approximately 46 mA with 20 Ω external resistance.
- Recorded an LED forward voltage of 3.60 V with 10 Ω external resistance.
- Calculated an LED current of approximately 61 mA with 10 Ω external resistance.
- Calculated LED electrical power consumption.
- Calculated external resistor power dissipation.
- Compared electrical characteristics between the 20 Ω and 10 Ω configurations.
- Documented increased overall brightness.
- Confirmed persistent uneven illumination at higher experimental currents.
- Established a temporary 10 Ω backlight configuration for supervised development testing.
- Documented the requirement for further electrical and thermal qualification.

#### LED Backlight – Parasitic Resistance Investigation

- Measured multimeter test lead resistance.
- Identified an initial cathode return path resistance of 9.2 Ω.
- Reduced the measured cathode return path resistance to 3.4 Ω.
- Calculated approximately 3.3 Ω after test lead compensation.
- Measured 105 Ω across a nominal 100 Ω external supply path.
- Investigated voltage losses within the breadboard assembly.
- Recorded individual voltage drops across external 10 Ω resistors.
- Compared individual resistor voltage drops with the complete resistor chain.
- Documented inconsistent voltage measurements.
- Recorded an approximately 23% current reduction during repeated measurements.
- Evaluated the influence of temporary jumper wires and laboratory leads.
- Documented unresolved voltage differences under higher backlight currents.
- Established the requirement to repeat current measurements after replacing temporary electrical connections.

#### Temperature Sensor

- Identified an additional electrically separate cable pair.
- Measured approximately 1.92 kΩ at ambient temperature.
- Verified a positive temperature coefficient.
- Identified the KTY81/210 and KTY81/220 as possible candidates.
- Documented provisional reference resistance characteristics.
- Prepared an experimental ESP32 ADC measurement concept.
- Documented potential automatic contrast compensation.
- Established requirements for future temperature calibration.
- Documented the uncertainty regarding the exact sensor model.

#### ESP32 Integration

- Selected the ESP32 DevKit V1 as the target platform.
- Defined the preliminary GPIO assignment.
- Defined the write-only 8-bit parallel interface.
- Evaluated logic-level compatibility.
- Proposed two SN74HCT245 level converters.
- Documented buffered data and control signal connections.
- Selected the U8g2 graphics library.
- Defined preliminary GPIO assignments for future peripherals.
- Prepared the initial hardware validation procedure.
- Defined independent GPIO verification requirements.
- Defined initial controller reset verification requirements.
- Documented the separation of LCD logic and backlight power circuits.
- Established preliminary requirements for electronic backlight brightness control.

#### Electrical Measurement Records

- Added structured electrical measurement records in CSV format.
- Added connector continuity measurements.
- Added power supply voltage measurements.
- Added semiconductor junction measurements.
- Added LCD bias resistor measurements.
- Added contrast control voltage measurements.
- Added calculated LCD bias currents.
- Added backlight resistance measurements.
- Added backlight voltage measurements.
- Added calculated backlight operating currents.
- Added calculated LED power consumption.
- Added calculated resistor power dissipation.
- Added temperature-dependent resistance observations.
- Added temporary connection resistance measurements.
- Added repeated measurements for investigation of electrical instability.
- Established consistent test identifiers across measurement files.
- Distinguished directly measured values from calculated values.
- Preserved unresolved measurement discrepancies.
- Preserved missing measurement values as empty fields.

#### Test Infrastructure

- Established unique test identifiers.
- Established test result classification criteria.
- Established evidence classification criteria.
- Established the DUT-001 hardware identifier.
- Established equipment identifiers.
- Added measurement uncertainty documentation.
- Added a standardized future test record template.
- Added a consolidated test matrix.
- Added investigation progress statistics.
- Added a technical findings register.
- Added electrical verification procedures.
- Added planned firmware verification procedures.
- Added planned LCD functional tests.
- Added planned stability and endurance tests.
- Added planned power-cycle testing.
- Added planned ESP32 reset recovery testing.
- Added planned wireless communication testing.
- Added planned continuous operation testing.

#### Documentation

- Added the main project README.
- Added hardware analysis documentation.
- Added component identification documentation.
- Added connector pinout documentation.
- Added power supply analysis.
- Added contrast control investigation.
- Added LED backlight investigation.
- Added temperature sensor investigation.
- Added ESP32 integration documentation.
- Added the consolidated test results and investigation log.
- Added reconstructed electrical diagrams using Mermaid.
- Added mathematical resistance calculations.
- Added electrical power calculations.
- Added measurement methodology documentation.
- Added experimental operating limitations.
- Added technical uncertainty documentation.
- Added the initial technical investigation roadmap.
- Added proposed firmware milestones.

#### Repository

- Created the initial repository structure.
- Added project-specific Git exclusions.
- Prepared directories for hardware documentation.
- Prepared directories for electrical measurement records.
- Prepared directories for photographic documentation.
- Prepared directories for firmware development.
- Prepared directories for hardware and stability tests.
- Prepared directories for manufacturer datasheets.
- Added placeholder files for empty directories.
- Added this changelog.

### Changed

#### Repository Organization

- Moved `.gitignore` from `docs/` to the repository root.
- Moved `CHANGELOG.md` from `docs/` to the repository root.
- Moved the hardware directory from `firmware/hardware/` to `hardware/`.
- Separated hardware documentation from firmware development.
- Reorganized electrical measurement directories.
- Moved current measurements into `measurements/current/`.
- Moved resistance measurements into `measurements/resistance/`.
- Moved voltage measurements into `measurements/voltage/`.
- Retained continuity measurements in `measurements/continuity/`.
- Standardized the repository directory structure.
- Improved preparation for future hardware and firmware integration.

#### Backlight Documentation

- Extended the initial backlight investigation.
- Updated the onboard resistor identification.
- Updated the reconstructed backlight supply circuit.
- Updated the electrical measurement methodology.
- Updated the current calculation methodology.
- Updated electrical power calculations.
- Updated the LED forward voltage characterization.
- Updated the uneven illumination investigation.
- Updated the proposed ESP32 brightness control architecture.
- Updated the experimental operating limitations.
- Updated the outstanding electrical investigation requirements.
- Reclassified the original 100 Ω configuration as the initial baseline.
- Updated the latest experimental configuration to 10 Ω external resistance.
- Documented the distinction between temporary and permanent wiring conditions.

#### Measurement Documentation

- Extended `measurements/current/current.csv`.
- Extended `measurements/voltage/voltage.csv`.
- Extended `measurements/resistance/resistance.csv`.
- Preserved the existing CSV column structures.
- Added alternative CN1 backlight supply measurements.
- Added extended external cable measurements.
- Added repeated current characterization records.
- Added explanatory notes regarding measurement uncertainty.
- Improved identification of nominal component values.
- Improved identification of calculated electrical values.

#### Test Results

- Updated BACKLIGHT-001 with resistor package identification.
- Updated BACKLIGHT-002 with measurement limitations.
- Updated BACKLIGHT-003 with extended optical observations.
- Added BACKLIGHT-004 for alternative CN1 pin 19 operation.
- Added BACKLIGHT-005 for extended external cable characterization.
- Increased the registered test count from 41 to 43.
- Increased the number of passed tests from 17 to 19.
- Extended the technical findings register from 12 to 16 findings.
- Updated the consolidated test matrix.
- Updated investigation statistics.
- Added a historical test statistics comparison.
- Updated the current experimental hardware configuration.
- Updated outstanding development milestones.
- Updated continuous operation test requirements.

### Fixed

#### Repository

- Corrected the location of the repository-wide `.gitignore`.
- Corrected the location of `CHANGELOG.md`.
- Corrected misplaced electrical measurement files.
- Corrected the hardware directory hierarchy.
- Verified repository-wide exclusion of macOS metadata files.

#### Documentation

- Corrected escaped Markdown headings in updated documents.
- Corrected malformed Markdown tables.
- Corrected escaped Markdown list markers.
- Corrected malformed Markdown links.
- Corrected escaped Mermaid diagram syntax.
- Corrected mathematical formula formatting.
- Corrected inconsistent references to the current backlight operating point.
- Corrected the distinction between initial and extended experimental measurements.

#### Measurement Records

- Removed unintended Markdown formatting from updated CSV files.
- Removed unintended HTML character entities from updated CSV files.
- Restored plain-text numerical values.
- Restored plain-text equipment identifiers.
- Corrected inconsistent measurement descriptions.
- Preserved over-range measurements without assigning artificial resistance values.
- Clarified the distinction between measured and calculated voltage drops.

### Removed

- Removed tracked `.DS_Store` files from the repository root.
- Removed tracked `.DS_Store` files from the measurements directory.
- Removed obsolete directory placement of hardware documentation.
- Removed obsolete references to the 100 Ω configuration as the current experimental operating point.

---

## Investigation History

### 2026-12-26 – Initial Hardware Investigation

The initial investigation established the electrical and physical
characteristics of the recovered LCD module.

Major activities included:

- Physical hardware inspection.
- Integrated circuit identification.
- Connector reconstruction.
- Electrical continuity measurements.
- Logic power supply identification.
- Negative voltage converter investigation.
- LCD bias network reconstruction.
- Contrast control investigation.
- Initial LED backlight operation.
- Preliminary temperature sensor identification.
- ESP32 integration planning.

The initial investigation established a functional electrical
baseline for subsequent development.

### Extended LED Backlight Investigation

The subsequent investigation focused on the onboard backlight
resistor network and the original external backlight cable.

Major activities included:

- Physical identification of R17 and R18.
- Verification of the alternative supply through CN1 pin 19.
- Investigation of additional connection resistance.
- Extended external resistor testing.
- Improved current calculation methods.
- LED forward voltage characterization.
- Electrical power calculations.
- Evaluation of illumination uniformity.
- Establishment of the latest temporary experimental configuration.

The exact measurement date of the extended investigation
was not recorded separately.

### Repository Consolidation

The repository structure was reorganized to support future
hardware documentation, electrical measurements, firmware
development and reproducible testing.

The original Git history has been retained.

---

## Current Investigation Status

| Category | Status |
|---|---|
| Hardware identification | Substantially completed |
| Digital connector reconstruction | Verified by continuity testing |
| Secondary connector reconstruction | Partially verified |
| Internal power supply | Verified under bench conditions |
| Negative voltage generation | Verified |
| LCD bias network | Verified |
| Contrast control | Partially verified |
| LED backlight functionality | Verified |
| Onboard backlight resistor network | Verified |
| Alternative CN1 pin 19 supply | Functionally verified |
| External A/K backlight supply | Functionally verified |
| Backlight illumination uniformity | Under investigation |
| Permanent backlight current limitation | Pending |
| Temperature sensor | Partially identified |
| Electrical measurement records | Established |
| Hardware schematic reconstruction | In progress |
| Photographic documentation | Pending |
| ESP32 interface design | Preliminary |
| Firmware development | In progress |
| Firmware compilation | Pending |
| GPIO verification | Pending |
| Logic-level conversion | Pending |
| Display communication | Pending |
| Graphical rendering | Pending |
| Stability testing | Pending |

---

## Current Experimental Backlight Configuration

The following configuration represents the latest supervised
backlight development test.

| Parameter | Value |
|---|---|
| Supply voltage | 5 V nominal |
| Positive connection | Original red backlight wire A |
| Negative connection | Original black backlight wire K |
| External series resistance | 10 Ω |
| LED forward voltage | 3.60 V |
| External resistor voltage drop | 0.610 V |
| Calculated LED current | 61.00 mA |
| Calculated LED electrical power | 219.60 mW |
| Calculated external resistor dissipation | 37.21 mW |
| Combined LED and resistor power | 256.81 mW |
| CN1 pin 19 | Disconnected |
| CN1 pin 20 | Disconnected |
| Overall brightness | Satisfactory |
| Illumination uniformity | Uneven |
| Continuous operation qualification | Pending |

### Backlight Operating Point History

| External resistance | LED forward voltage | Estimated LED current |
|---:|---:|---:|
| 1,000 Ω | Not recorded | Unknown |
| 660 Ω | Not recorded | Unknown |
| 330 Ω | 2.66 V | 7.09 mA |
| 220 Ω | 2.72 V | 10.36 mA |
| 100 Ω | 2.84 V | 21.60 mA |
| 50 Ω | Not recorded | Unknown |
| 40 Ω | Not recorded | Unknown |
| 30 Ω | Not recorded | Unknown |
| 20 Ω | 3.38 V | 46.00 mA |
| 10 Ω | 3.60 V | 61.00 mA |

The initial current estimates were calculated using the nominal
supply voltage and measured LED forward voltage.

The final two current estimates were calculated using directly
measured voltage drops across individual 10 Ω resistors.

> [!WARNING]
> The current 10 Ω configuration has only been evaluated under
> temporary experimental wiring conditions.
>
> Additional voltage losses have been observed within the test
> assembly.
>
> The final LED current may increase significantly when replacing
> temporary connections with permanent low-resistance wiring.
>
> The manufacturer's rated continuous backlight current remains
> unknown.

---

## Current Test Statistics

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

### Test Progress

| Parameter | Value |
|---|---:|
| Registered tests | 43 |
| Tests with recorded results | 26 |
| Tests without recorded results | 17 |
| Tests classified as PASS | 19 |
| Open technical findings | 16 |
| High-priority findings | 9 |
| Medium-priority findings | 7 |

The test statistics represent the current investigation register.

They do not represent the overall project completion percentage.

Detailed test results are available in
[Test Results and Investigation Log](docs/test-results.md).

---

## Known Issues

### LCD Hardware

- The nominal LCD operating voltage remains unknown.
- The intended external contrast control circuit remains unknown.
- Floating contrast input measurements contain a polarity discrepancy.
- The installed frequency reference carries a marking above the published controller oscillator specification used for comparison.
- The actual controller oscillator frequency has not been measured.
- The individual LM324 amplifier channels require further verification.
- Successful graphical communication has not yet been demonstrated.

### LED Backlight

- The backlight exhibits uneven illumination.
- The original backlight supply voltage remains unknown.
- The maximum permissible backlight current remains unknown.
- The actual power rating of R17 and R18 remains unconfirmed.
- The intended supply voltage for CN1 pin 19 remains unknown.
- The function of CN1 pin 20 remains unresolved.
- Temporary electrical connections introduce additional voltage losses.
- The final backlight current-limiting circuit remains unverified.
- Continuous backlight operation remains unqualified.

### Temperature Sensor

- The exact temperature sensor model remains unconfirmed.
- Temperature calibration remains pending.
- The original temperature compensation implementation remains unknown.

### ESP32 Integration

- The proposed GPIO assignment requires physical validation.
- Logic-level conversion requires physical validation.
- Power sequencing requires verification.
- Controller communication remains unverified.
- Firmware compilation and upload remain pending.
- Total operating current remains unknown.

---

## Planned

### Hardware Documentation

- Add photographic hardware documentation.
- Document PCB front and rear views.
- Document individual integrated circuits.
- Document the original cable connections.
- Document component measurement locations.
- Document the experimental breadboard assembly.
- Create custom schematic symbols for the recovered LCD module.
- Create or verify an ESP32 DevKit V1 schematic symbol.
- Reconstruct the verified portions of the original LCD circuitry.
- Create the complete experimental wiring schematic.
- Document the proposed permanent hardware design.

### Electrical Investigation

- Improve temporary electrical connections.
- Verify voltage losses under reproducible conditions.
- Measure total LCD logic current.
- Measure backlight current directly.
- Verify the original backlight supply requirements where possible.
- Investigate the internal LED configuration.
- Evaluate backlight temperature characteristics.
- Establish the final backlight current-limiting circuit.
- Complete contrast control characterization.
- Verify the LCD bias voltage range.
- Verify the controller oscillator frequency.
- Investigate remaining unpopulated PCB circuitry.

### ESP32 Hardware Integration

- Verify the exact ESP32 development board revision.
- Verify ESP32 GPIO operation.
- Validate the level conversion circuitry.
- Verify power sequencing.
- Verify startup signal states.
- Verify hardware reset behavior.
- Establish a reliable electrical interface.
- Verify operation of the parallel data bus.

### Firmware Development

- Integrate the initial ESP32 test firmware into the repository.
- Establish a reproducible firmware build environment.
- Implement serial diagnostic commands.
- Implement individual GPIO tests.
- Implement LCD controller initialization.
- Establish functional LCD controller communication.
- Render the first graphical test image.
- Verify complete framebuffer addressing.
- Evaluate display refresh performance.
- Implement graphical test patterns.
- Implement adjustable contrast control.
- Implement electronic backlight brightness control.
- Calibrate the recovered temperature sensor.
- Investigate automatic temperature compensation.
- Integrate the rotary encoder.
- Implement a graphical user interface.

### Validation and Stability

- Perform repeated power-cycle tests.
- Verify ESP32 reset recovery.
- Evaluate wireless communication during display operation.
- Monitor total power consumption.
- Monitor temperature-dependent behavior.
- Perform extended stability testing.
- Document hardware and firmware limitations.
- Establish reproducible validation procedures.

---

## Release History

No firmware release has been published.

The project is currently in the hardware investigation and initial
firmware development phase.

## Proposed Firmware Milestones

| Version | Milestone | Status |
|---|---|---|
| 0.1.0 | Initial ESP32 GPIO test firmware | Planned |
| 0.2.0 | LCD controller initialization | Planned |
| 0.3.0 | Basic graphical rendering | Planned |
| 0.4.0 | Contrast control integration | Planned |
| 0.5.0 | Backlight brightness control | Planned |
| 0.6.0 | Temperature sensor integration | Planned |
| 0.7.0 | Rotary encoder and menu system | Planned |
| 0.8.0 | Wireless connectivity | Planned |
| 0.9.0 | Stability and integration testing | Planned |
| 1.0.0 | First validated stable release | Planned |

These milestones represent the current development roadmap and
may change as the hardware investigation progresses.

## Versioning Policy

- MAJOR versions indicate incompatible changes to established interfaces.
- MINOR versions introduce backwards-compatible functionality.
- PATCH versions contain backwards-compatible bug fixes.
- Versions below 1.0.0 represent initial development.
- Experimental firmware builds may be identified using pre-release labels.

## Related Documentation

### Hardware Documentation

- [Project Overview](README.md)
- [Hardware Analysis](docs/hardware-analysis.md)
- [Component Identification](docs/component-identification.md)
- [Connector Pinout](docs/pinout.md)
- [Power Supply Analysis](docs/power-supply.md)
- [Contrast Control](docs/contrast-control.md)
- [Backlight Analysis](docs/backlight.md)
- [Temperature Sensor](docs/temperature-sensor.md)
- [ESP32 Integration](docs/esp32-integration.md)
- [Test Results](docs/test-results.md)

### Electrical Measurement Records

- [Continuity Measurements](measurements/continuity/continuity.csv)
- [Voltage Measurements](measurements/voltage/voltage.csv)
- [Resistance Measurements](measurements/resistance/resistance.csv)
- [Current Measurements](measurements/current/current.csv)

---

Project investigation started on 26 December 2026.

**Project status:** Active development.

**Current milestone:** Hardware documentation and initial ESP32 integration.