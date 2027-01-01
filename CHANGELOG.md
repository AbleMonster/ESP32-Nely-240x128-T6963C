# Changelog

All notable changes to the ESP32-Nely-240x128-T6963C project
will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

Future firmware releases will follow
[Semantic Versioning](https://semver.org/).

---

## [Unreleased]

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
- Identified the originally unpopulated CN1 pin 19 and pin 20 positions.
- Verified CN1 pin 19 as an alternative positive backlight supply connection.
- Identified CN1 pin 20 as the internally generated negative voltage output VEE.
- Verified CN1 pin 20 operation through physical voltage measurements.
- Established the functional external contrast control connection between CN1 pin 20 and CN1 pin 4.
- Documented the separate backlight and temperature sensor connections.

#### Power Supply

- Verified operation with an external 5 V logic supply.
- Reconstructed the cascaded negative voltage generation circuitry.
- Verified approximately −5 V at the first inverter output.
- Verified −14.8 V at the second inverter output during initial testing.
- Verified approximately −14.2 V at CN1 pin 20 during subsequent testing.
- Documented the theoretical voltage conversion architecture.
- Identified the effective supply voltage of the second converter.
- Investigated negative supply response under changing load conditions.
- Documented potential power sequencing requirements.
- Investigated voltage losses within temporary electrical connections.
- Documented additional resistance within the experimental supply and return paths.
- Established independent ESP32 USB and LCD power supplies.
- Established a common ground reference.
- Documented the unused external 3.3 V supply rail.
- Investigated supply voltage variations during breadboard operation.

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
- Investigated multiple external potentiometer configurations.
- Established negative voltage operation of the contrast control input.
- Implemented an external 100 kΩ trimmer and 10 kΩ fixed resistor network.
- Obtained the first visible LCD content at approximately −11.1 V.
- Established satisfactory display readability at approximately −12.4 V.
- Verified functional manual contrast adjustment.
- Confirmed visible LCD operation without backlight illumination.
- Documented the relationship between contrast voltage and display visibility.

#### LED Backlight – Initial Investigation

- Identified the external LED backlight cable pair.
- Verified LED anode and cathode connections.
- Identified two parallel 15 Ω onboard resistors.
- Verified the nominal equivalent resistance of 7.5 Ω.
- Investigated the active current path.
- Verified external current-limited backlight operation.
- Recorded LED forward voltage characteristics.
- Calculated experimental LED operating currents.
- Established an initial experimental baseline of approximately 21.6 mA.
- Investigated uneven illumination.
- Verified electrical continuity between opposite backlight terminals.
- Documented the mirrored polarity of opposite-side connection points.
- Verified that the onboard resistor network is bypassed during operation through the original A/K cable.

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
- Verified backlight operation with CN1 pin 20 disconnected during isolated backlight testing.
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

#### LED Backlight – Integrated Prototype

- Added BACKLIGHT-006.
- Integrated the external backlight cable into the functional LCD prototype.
- Implemented R1 as a 10 Ω external series resistor.
- Connected LED_A through R1 to the external 5 V supply.
- Connected LED_K to the common ground.
- Retained CN1 pin 19 as an unused alternative connection.
- Verified simultaneous LCD rendering and backlight operation.
- Verified LCD readability with the backlight disabled.
- Documented the current fixed-brightness configuration.
- Established requirements for future electronic brightness control.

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
- Included the separate temperature sensor connections in the LCD schematic symbol.
- Reserved D34 as a potential future ADC input.
- Documented the proposed 2.2 kΩ measurement divider.

#### ESP32 Development Environment

- Selected the ESP32 DevKit V1 as the development platform.
- Identified the installed ESP32-D0WD-V3 silicon revision 3.1.
- Verified the dual-core 240 MHz processor configuration.
- Verified the installed 4 MB flash memory.
- Identified the CP2102 USB-to-UART interface.
- Established a macOS development environment.
- Installed Visual Studio Code and PlatformIO.
- Established a working Arduino framework configuration.
- Configured the `esp32devkit` PlatformIO environment.
- Configured the `esp32doit-devkit-v1` board target.
- Established a reproducible build using Espressif 32 platform version 6.12.0.
- Verified successful firmware compilation.
- Verified successful firmware upload.
- Verified firmware image integrity after flashing.
- Verified serial communication at 115200 baud.
- Established a reliable experimental upload speed of 57600 baud.
- Established the firmware directory structure.

#### ESP32 Hardware Integration

- Established the physical ESP32 GPIO assignment.
- Implemented an 8-bit parallel LCD data bus.
- Extended the initial write-only interface to bidirectional operation.
- Implemented independent read and write control signals.
- Implemented chip enable control.
- Implemented command and data selection.
- Implemented an inverted transistor-based hardware reset circuit.
- Implemented resistive input voltage reduction for all eight data lines.
- Implemented individual data-line pull-down resistors.
- Implemented series resistors on the digital control signals.
- Implemented a read-control pull-up referenced to the ESP32 3.3 V supply.
- Established common ground between both power supplies.
- Verified the complete data bus using static output patterns.
- Verified control signal switching.
- Verified transistor-based reset operation.
- Verified bidirectional communication using the experimental resistor network.
- Documented the limitations of the passive electrical interface.

#### Hardware Reset Circuit

- Selected the 2N2222A NPN transistor for external reset control.
- Performed semiconductor junction testing.
- Implemented a 1 kΩ base resistor.
- Implemented a 100 kΩ base pull-down resistor.
- Connected the transistor collector to CN1 pin 9.
- Connected the transistor emitter to ground.
- Connected the transistor control circuit to ESP32 D22.
- Implemented inverted firmware reset logic.
- Measured an active reset voltage of approximately 0.04 V.
- Measured an inactive reset voltage of approximately 4.88 V.
- Verified functional controller reset operation.

#### Bidirectional Data Bus

- Implemented eight individual 5 kΩ series resistors.
- Implemented eight individual 10 kΩ pull-down resistors.
- Located the pull-down resistors on the ESP32 side of the interface.
- Implemented dynamic GPIO direction switching.
- Verified individual data-line switching.
- Verified simultaneous LOW and HIGH output patterns.
- Measured approximately 3.04 V during selected LCD status reads.
- Verified controller-to-ESP32 data transfer.
- Verified ESP32-to-controller data transfer.
- Verified all eight data bits through RAM pattern testing.
- Documented remaining logic-level margin limitations.
- Established the need for further electrical qualification before PCB production.

#### Firmware Development

- Created the initial PlatformIO firmware project.
- Added `platformio.ini`.
- Added `include/pins.h`.
- Added `src/main.cpp`.
- Implemented centralized GPIO definitions.
- Implemented centralized signal polarity definitions.
- Implemented ordered parallel data bus definitions.
- Implemented serial diagnostic communication.
- Implemented command-based hardware diagnostics.
- Implemented individual GPIO control.
- Implemented parallel data bus output.
- Implemented parallel data bus input.
- Implemented configurable GPIO direction switching.
- Implemented LCD hardware reset.
- Implemented bus idle control.
- Implemented LCD command transmission.
- Implemented LCD parameter transmission.
- Implemented 16-bit register configuration.
- Implemented experimental write timing sequences.
- Implemented controller status reading.
- Implemented repeated controller status scanning.
- Implemented continuous status monitoring.
- Implemented static bus diagnostics.
- Implemented LCD RAM write and read testing.
- Implemented LCD initialization.
- Implemented text rendering.
- Implemented graphics rendering.
- Implemented horizontal test bars.
- Implemented checkerboard test patterns.
- Implemented graphical memory fill and clear operations.
- Implemented display disable functionality.
- Implemented experimental alternative display memory strides.
- Established diagnostic firmware build V0.0.7.

#### T6963C Controller Communication

- Established successful bidirectional communication with the Toshiba T6963CFG.
- Verified controller status register access.
- Recorded status values `0x23` and `0xA3`.
- Verified STA0 command readiness.
- Verified STA1 data readiness.
- Completed 20 consecutive successful status reads.
- Verified command transmission.
- Verified parameter transmission.
- Verified address pointer configuration through RAM access.
- Verified external display memory access.
- Recorded status value `0x2B` during the RAM test.
- Established functional controller initialization.
- Verified visible text and graphical output.

#### LCD RAM Verification

- Implemented a dedicated RAM write/read diagnostic.
- Selected the temporary test address range `0x0300–0x030F`.
- Implemented 16 individual test patterns.
- Verified all-zero and all-one patterns.
- Verified alternating bit patterns.
- Verified individual walking-one patterns.
- Verified grouped bit patterns.
- Completed all 16 comparisons successfully.
- Recorded zero mismatches.
- Established functional bidirectional display memory access.
- Documented the remaining requirement for complete SRAM integrity testing.

#### LCD Rendering

- Established functional text mode.
- Established functional graphics mode.
- Verified visible character rendering.
- Verified visible graphical test output.
- Verified manual contrast adjustment during display operation.
- Established the standard 30-byte graphics row configuration.
- Established the standard 30-column text configuration.
- Documented the relationship between hardware font selection and display memory stride.
- Calculated the native monochrome framebuffer size of 3,840 bytes.
- Established a dedicated text memory region.
- Established a dedicated graphics memory region.
- Documented outstanding full-framebuffer validation requirements.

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

#### Schematic Development

- Established an EasyEDA Pro hardware development project.
- Created a custom Nely LCD module schematic symbol.
- Created an ESP32 DevKit V1 schematic representation.
- Created an ELEGOO breadboard power supply representation.
- Established the initial hardware test schematic V0.0.1.
- Developed the functional prototype schematic V0.0.2.
- Documented all 20 CN1 connector positions.
- Documented separate LED backlight connections.
- Documented separate temperature sensor connections.
- Documented the external contrast adjustment circuit.
- Documented the transistor-based hardware reset circuit.
- Documented the bidirectional resistor-based data interface.
- Documented all digital control connections.
- Documented independent supply connections.
- Added electrical operating notes.
- Added measured voltage references.
- Added prototype validation information.
- Added unused connection descriptions.
- Documented the distinction between breadboard validation and PCB qualification.

#### Perfboard Prototype Planning

- Created a separate EasyEDA Pro perfboard planning document.
- Established a 90 × 70 mm board outline.
- Established a 2.54 mm component placement grid.
- Established a 31 × 26 position layout.
- Created a graphical representation of 806 individual solder positions.
- Selected an isolated-pad perfboard for the next physical prototype.
- Established the basis for future component placement and wiring planning.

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
- Added firmware verification procedures.
- Added LCD functional tests.
- Added controller status verification tests.
- Added LCD RAM verification tests.
- Added graphical rendering verification.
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
- Documented successful prototype operation.
- Documented the current hardware and firmware revisions.
- Documented the verified GPIO assignment.
- Documented diagnostic firmware functionality.
- Documented the current display memory configuration.
- Documented remaining hardware qualification requirements.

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

---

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
- Improved preparation for hardware and firmware integration.

#### ESP32 Interface Architecture

- Replaced the preliminary write-only interface with a bidirectional interface.
- Replaced the permanently connected `RD_N` supply connection with active ESP32 control.
- Assigned ESP32 D4 to `RD_N`.
- Replaced the initial buffered interface proposal with an experimental passive resistor network for the breadboard prototype.
- Implemented separate control and data signal conditioning.
- Changed the LCD reset connection to an inverted transistor-controlled circuit.
- Updated the GPIO assignment to match the physically tested prototype.
- Updated the proposed peripheral assignments to account for the occupied D4 connection.
- Changed the initial graphics library approach to direct controller communication for diagnostic development.

#### PlatformIO Configuration

- Changed the Espressif 32 platform dependency from an unrestricted version to `espressif32@6.12.0`.
- Changed the firmware upload speed from 115200 baud to 57600 baud.
- Retained the serial monitor speed of 115200 baud.
- Retained the `esp32doit-devkit-v1` board configuration.
- Retained the Arduino framework.
- Established a working configuration for the Intel-based macOS development system.

#### Contrast Control

- Reclassified CN1 pin 20 from an unknown connection to the verified VEE output.
- Replaced the initial ground-referenced contrast experiments with a negative voltage adjustment network.
- Changed the external contrast adjustment configuration to a 100 kΩ trimmer and 10 kΩ fixed resistor.
- Established approximately −12.4 V as the experimentally verified readable operating point.
- Updated contrast control status from partial electrical verification to functional prototype verification.
- Updated the contrast control documentation to distinguish experimental measurements from manufacturer specifications.

#### Backlight Documentation

- Extended the initial backlight investigation.
- Updated onboard resistor identification.
- Updated the reconstructed backlight supply circuit.
- Updated the electrical measurement methodology.
- Updated the current calculation methodology.
- Updated electrical power calculations.
- Updated the LED forward voltage characterization.
- Updated the uneven illumination investigation.
- Updated the proposed ESP32 brightness control architecture.
- Updated the experimental operating limitations.
- Updated outstanding electrical investigation requirements.
- Reclassified the original 100 Ω configuration as the initial baseline.
- Updated the latest experimental configuration to 10 Ω external resistance.
- Documented the distinction between temporary and permanent wiring conditions.
- Clarified that CN1 pin 19 remains disconnected in the integrated prototype.
- Clarified that CN1 pin 20 is used exclusively by the external contrast adjustment circuit.

#### Hardware Documentation

- Updated the hardware schematic revision from V0.0.1 to V0.0.2.
- Updated the connector pinout to reflect physical verification.
- Updated the hardware architecture description.
- Updated the power supply documentation.
- Updated the identified negative voltage output.
- Updated the external reset circuit documentation.
- Updated the bidirectional data interface documentation.
- Updated the temperature sensor integration proposal.
- Updated the hardware investigation status.
- Updated outstanding electrical qualification requirements.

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
- Added BACKLIGHT-006 for integrated prototype operation.
- Extended the contrast control investigation.
- Extended ESP32 hardware verification.
- Extended firmware verification.
- Extended LCD functional verification.
- Added controller status register verification.
- Added LCD RAM write/read verification.
- Added text rendering verification.
- Increased the registered test count from 41 to 43 during the extended backlight investigation.
- Subsequently increased the registered test count from 43 to 52.
- Increased the number of passed tests from 17 to 19 during the extended backlight investigation.
- Subsequently increased the number of passed tests from 19 to 30.
- Extended the technical findings register from 12 to 16 findings.
- Subsequently extended the technical findings register to 21 findings.
- Updated the consolidated test matrix.
- Updated investigation statistics.
- Extended the historical test statistics comparison.
- Updated the current experimental hardware configuration.
- Updated outstanding development milestones.
- Updated continuous operation test requirements.

---

### Fixed

#### Repository

- Corrected the location of the repository-wide `.gitignore`.
- Corrected the location of `CHANGELOG.md`.
- Corrected misplaced electrical measurement files.
- Corrected the hardware directory hierarchy.
- Verified repository-wide exclusion of macOS metadata files.

#### Hardware

- Corrected the initially incorrect LCD D6 connection to ESP32 D35.
- Connected LCD D6 to the intended ESP32 D33 output-capable pin.
- Corrected the initial interpretation of CN1 pin 20.
- Corrected the external contrast adjustment voltage reference.
- Resolved the previously blank LCD output through negative contrast voltage adjustment.
- Corrected the distinction between the external backlight cable and the alternative CN1 backlight connection.
- Corrected the distinction between the internal LCD bias transistor and the external reset transistor.

#### Firmware and Development Environment

- Resolved the initial PlatformIO dependency installation blockage by selecting a working platform version.
- Established successful compilation with the selected Arduino framework.
- Worked around unsuccessful firmware uploads at 115200 baud by reducing the upload speed.
- Verified successful firmware execution following upload.
- Corrected the firmware reset polarity for the external NPN transistor.
- Updated the diagnostic interface to support LCD read operations.

#### Documentation

- Corrected escaped Markdown headings in updated documents.
- Corrected malformed Markdown tables.
- Corrected escaped Markdown list markers.
- Corrected malformed Markdown links.
- Corrected escaped Mermaid diagram syntax.
- Corrected mathematical formula formatting.
- Corrected inconsistent references to the current backlight operating point.
- Corrected the distinction between initial and extended experimental measurements.
- Corrected obsolete references to CN1 pin 20 as an unused or unknown connection.
- Corrected obsolete references to the permanently disabled LCD read interface.
- Corrected obsolete references to pending controller communication.
- Corrected obsolete references to pending initial graphical rendering.

#### Measurement Records

- Removed unintended Markdown formatting from updated CSV files.
- Removed unintended HTML character entities from updated CSV files.
- Restored plain-text numerical values.
- Restored plain-text equipment identifiers.
- Corrected inconsistent measurement descriptions.
- Preserved over-range measurements without assigning artificial resistance values.
- Clarified the distinction between measured and calculated voltage drops.

---

### Removed

- Removed tracked `.DS_Store` files from the repository root.
- Removed tracked `.DS_Store` files from the measurements directory.
- Removed obsolete directory placement of hardware documentation.
- Removed obsolete references to the 100 Ω configuration as the current experimental operating point.
- Removed the permanent `RD_N` connection to +5 V from the active prototype.
- Removed the requirement for a write-only firmware architecture.
- Removed the preliminary assumption that CN1 pin 20 was unused.
- Removed the dependency on active level converters from the current experimental breadboard configuration.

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

The initial investigation established an electrical baseline for
subsequent development.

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

The repository structure was reorganized to support hardware
documentation, electrical measurements, firmware development
and reproducible testing.

The original Git history has been retained.

### 2026-12-29 – ESP32 Development Environment

The ESP32 development environment was established using
Visual Studio Code, PlatformIO and the Arduino framework.

Initial dependency installation and firmware upload difficulties
were investigated.

Successful firmware compilation, upload and serial communication
were subsequently established.

The initial firmware confirmed correct execution on the ESP32
development board.

### ESP32 Electrical Integration

The ESP32 was connected to the reconstructed LCD interface.

Individual GPIO signals were verified before establishing
complete controller communication.

The investigation included:

- Parallel data bus switching.
- Digital control signal verification.
- Hardware reset transistor testing.
- Static output voltage measurements.
- Experimental write-only controller communication.
- Experimental bidirectional controller communication.
- Passive data-line voltage reduction.
- Controller status register access.
- Display memory write/read testing.

### Successful LCD Controller Communication

The experimental bidirectional interface established reliable
controller status access during the recorded diagnostic tests.

A dedicated display memory test successfully verified 16
independent data patterns.

These results established functional communication between
the ESP32 and the Toshiba T6963CFG.

The LCD remained visually blank during the initial successful
communication tests.

### Successful Contrast Control and Display Operation

Further investigation identified CN1 pin 20 as the internally
generated negative voltage output.

An external adjustable resistor network was connected between
VEE and ground.

The trimmer wiper was connected to CN1 pin 4.

The first visible display content appeared at approximately
−11.1 V.

Satisfactory readability was subsequently achieved at
approximately −12.4 V.

Successful text and graphical rendering were confirmed.

This established the first functional standalone operation of
the recovered LCD module using the ESP32.

### 2026-12-31 – Hardware Revision V0.0.2

The functional breadboard configuration was documented
in EasyEDA Pro.

The updated schematic includes:

- ESP32 DevKit V1.
- Nely LCD module.
- External power supply.
- Bidirectional data bus.
- Digital control signal conditioning.
- Hardware reset circuit.
- Negative contrast adjustment circuit.
- External LED backlight supply.
- Separate temperature sensor connections.
- Electrical measurement references.
- Prototype validation notes.

The schematic represents the experimentally tested breadboard
configuration.

### 2026-12-31 – Perfboard Prototype Planning

Initial planning began for transferring the breadboard circuit
to a soldered perfboard assembly.

The selected board provides:

- 90 × 70 mm physical dimensions.
- 2.54 mm component spacing.
- 31 × 26 individual solder positions.
- 806 individual solder positions.
- Electrically isolated copper pads.

Physical assembly and electrical verification remain pending.

### 2027-01-01 – Documentation Consolidation

The technical documentation was revised to reflect the
functional prototype.

The revision incorporates:

- Hardware revision V0.0.2.
- Diagnostic firmware V0.0.7.
- Verified connector assignments.
- Verified ESP32 connections.
- Successful controller communication.
- Successful display memory testing.
- Functional contrast adjustment.
- Successful text rendering.
- Successful graphical rendering.
- Updated electrical limitations.
- Updated investigation statistics.
- Updated technical findings.
- Updated development priorities.

---

## Current Hardware Configuration

| Parameter | Configuration |
|---|---|
| Hardware revision | V0.0.2 |
| Firmware build | V0.0.7 |
| Prototype type | Breadboard |
| Microcontroller | ESP32 DevKit V1 |
| ESP32 silicon | ESP32-D0WD-V3 |
| Display | NT-G2401281A-FFSESW-NY |
| Controller | Toshiba T6963CFG |
| Resolution | 240 × 128 pixels |
| Display memory | 32 KiB external SRAM |
| Interface | 8-bit bidirectional parallel |
| ESP32 supply | USB-C |
| LCD supply | External 5 V |
| Ground | Common |
| Data interface | Passive resistor network |
| Reset interface | 2N2222A NPN transistor |
| Contrast control | External manual trimmer |
| Backlight control | Fixed external series resistor |
| Temperature sensor | Disconnected |
| Rotary encoder | Pending |
| Wireless communication | Pending |

---

## Current ESP32 Pin Assignment

| LCD signal | CN1 pin | ESP32 pin | Direction |
|---|---:|---|---|
| D0 | 10 | D13 | Bidirectional |
| D1 | 11 | D14 | Bidirectional |
| D2 | 12 | D25 | Bidirectional |
| D3 | 13 | D26 | Bidirectional |
| D4 | 14 | D27 | Bidirectional |
| D5 | 15 | D32 | Bidirectional |
| D6 | 16 | D33 | Bidirectional |
| D7 | 17 | D23 | Bidirectional |
| WR_N | 5 | D18 | Output |
| RD_N | 6 | D4 | Output |
| CE_N | 7 | D19 | Output |
| C/D | 8 | D21 | Output |
| RESET_N | 9 | D22 via Q1 | Output |

The current implementation uses 13 ESP32 GPIO connections.

---

## Current Experimental Contrast Configuration

| Parameter | Value |
|---|---|
| Negative voltage source | CN1 pin 20 |
| Contrast input | CN1 pin 4 |
| VEE measured during testing | Approximately −14.2 V |
| PR1 | 100 kΩ trimmer |
| PR1 marking | W104 |
| R2 | 10 kΩ |
| First visible display content | Approximately −11.1 V |
| Readable operating point | Approximately −12.4 V |
| Adjustment method | Manual |
| Electronic adjustment | Pending |
| Temperature compensation | Pending |

All voltage measurements are referenced to the common ground.

The listed voltages were recorded during separate experimental
measurements.

> [!IMPORTANT]
> The measured contrast operating point applies to the specific
> recovered display sample.
>
> The manufacturer's nominal contrast voltage and permissible
> adjustment range remain unconfirmed.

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
| Schematic reference | R1 |
| LED forward voltage | 3.60 V |
| External resistor voltage drop | 0.610 V |
| Calculated LED current | 61.00 mA |
| Calculated LED electrical power | 219.60 mW |
| Calculated external resistor dissipation | 37.21 mW |
| Combined LED and resistor power | 256.81 mW |
| CN1 pin 19 | Disconnected |
| CN1 pin 20 | Connected to contrast adjustment circuit |
| Overall brightness | Satisfactory |
| Illumination uniformity | Uneven |
| Electronic brightness control | Pending |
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

## Current Firmware Configuration

| Parameter | Configuration |
|---|---|
| Firmware build | V0.0.7 |
| Firmware type | Hardware diagnostic firmware |
| Development environment | Visual Studio Code |
| Build system | PlatformIO |
| PlatformIO Core | 6.2.0 |
| Platform | espressif32@6.12.0 |
| Board | esp32doit-devkit-v1 |
| Framework | Arduino |
| Build environment | esp32devkit |
| Upload protocol | esptool |
| Upload speed | 57600 baud |
| Serial monitor | 115200 baud |
| Compiler warnings | -Wall, -Wextra |
| Host architecture | macOS x86_64 |
| Communication | Bidirectional parallel |
| Graphics implementation | Direct controller access |

### Available Diagnostic Commands

| Command | Function |
|---|---|
| `help` | Display command overview |
| `idle` | Set bus to idle state |
| `reset` | Perform hardware reset |
| `status` | Read controller status |
| `scan` | Perform 20 status reads |
| `read` | Establish static status read |
| `bus` | Display data bus input levels |
| `monitor` | Start continuous status monitoring |
| `stop` | Stop continuous diagnostics |
| `ram` | Perform RAM write/read test |
| `init30` | Initialize 30-column configuration |
| `init40` | Initialize experimental 40-column configuration |
| `text` | Render text using 30 columns |
| `text40` | Render text using experimental 40-column configuration |
| `fill` | Fill graphics memory |
| `clear` | Clear graphics memory |
| `bars` | Render horizontal bars |
| `bars40` | Render bars using experimental 40-byte stride |
| `checker` | Render checkerboard pattern |
| `off` | Disable display output |

The 40-column diagnostic commands modify the configured
display memory stride.

Physical font selection remains controlled by the LCD hardware.

---

## Verified Controller Communication

### Status Register Scan

| Parameter | Result |
|---|---|
| Total status reads | 20 |
| Ready responses | 20 |
| All LOW responses | 0 |
| All HIGH responses | 0 |
| Other responses | 0 |
| Observed status values | 0x23, 0xA3 |
| STA0 | Ready |
| STA1 | Ready |
| Result | PASS |

### RAM Write/Read Test

| Parameter | Result |
|---|---|
| Start address | 0x0300 |
| End address | 0x030F |
| Test patterns | 16 |
| Successful comparisons | 16 |
| Failed comparisons | 0 |
| Final status | 0x2B |
| Result | PASS |

### Tested Data Patterns

```text
00 FF AA 55
01 02 04 08
10 20 40 80
0F F0 33 CC
```

The successful RAM test establishes functional data transfer
and memory access across the tested addresses.

Complete verification of the available 32 KiB SRAM remains pending.

---

## Current Display Memory Configuration

| Parameter | Value |
|---|---|
| Display resolution | 240 × 128 pixels |
| Font configuration | 8 × 8 pixels |
| Text columns | 30 |
| Text rows | 16 |
| Text home address | 0x0000 |
| Text area | 30 bytes |
| Text memory size | 480 bytes |
| Text memory range | 0x0000–0x01DF |
| Diagnostic RAM test range | 0x0300–0x030F |
| Graphics home address | 0x0400 |
| Graphics area | 30 bytes |
| Graphics memory size | 3,840 bytes |
| Graphics memory range | 0x0400–0x12FF |
| Available external SRAM | 32,768 bytes |

---

## Current Investigation Status

| Category | Status |
|---|---|
| Hardware identification | Substantially completed |
| Digital connector reconstruction | Verified |
| Secondary connector reconstruction | Partially verified |
| Internal power supply | Verified under bench conditions |
| Negative voltage generation | Verified |
| Negative voltage output identification | Verified |
| LCD bias network | Verified |
| Manual contrast control | Functionally verified |
| LED backlight functionality | Verified |
| Onboard backlight resistor network | Verified |
| Alternative CN1 pin 19 supply | Functionally verified |
| External A/K backlight supply | Functionally verified |
| Backlight illumination uniformity | Under investigation |
| Permanent backlight current limitation | Pending |
| Temperature sensor | Partially identified |
| Electrical measurement records | Established |
| Prototype schematic | V0.0.2 |
| Photographic documentation | Pending consolidation |
| ESP32 interface | Functionally verified |
| Firmware development | In progress |
| Firmware compilation | Verified |
| Firmware upload | Verified |
| Serial communication | Verified |
| GPIO verification | Verified |
| Hardware reset | Functionally verified |
| Passive data interface | Functionally verified |
| Logic-level margin qualification | Pending |
| Bidirectional communication | Verified |
| Controller status access | Verified |
| LCD RAM write/read | 16/16 PASS |
| Text rendering | Verified |
| Graphical rendering | Verified |
| Complete framebuffer verification | Pending |
| Perfboard planning | In progress |
| Perfboard assembly | Pending |
| Dedicated PCB design | Pending |
| Continuous operation testing | Pending |
| Stability testing | Pending |

---

## Current Test Statistics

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

### Test Progress

| Parameter | Value |
|---|---:|
| Registered tests | 52 |
| Tests with recorded results | 43 |
| Tests without recorded results | 9 |
| Tests classified as PASS | 30 |
| Recorded result coverage | 82.69% |
| Total technical findings | 21 |
| Open technical findings | 15 |
| High-priority open findings | 8 |
| Medium-priority open findings | 7 |
| Resolved findings | 4 |
| Findings with workarounds | 2 |

### Historical Test Statistics

| Investigation stage | Registered | PASS |
|---|---:|---:|
| Initial investigation | 41 | 17 |
| Extended backlight investigation | 43 | 19 |
| Functional ESP32 prototype | 52 | 30 |

The test statistics represent the current investigation register.

Recorded result coverage does not represent overall project
completion or production readiness.

Detailed test results are available in
[Test Results and Investigation Log](docs/test-results.md).

---

## Known Issues

### LCD Hardware

- The manufacturer's nominal LCD bias voltage remains unknown.
- The manufacturer's intended external contrast control circuit remains unknown.
- The permissible contrast adjustment range remains unconfirmed.
- Floating contrast input measurements contain a historical polarity discrepancy.
- The installed frequency reference carries a marking above the published controller oscillator specification used for comparison.
- The actual controller oscillator frequency has not been measured.
- The individual LM324 amplifier channels require further verification.
- The complete display memory requires additional integrity testing.
- Full pixel addressing requires systematic verification.

### LED Backlight

- The backlight exhibits uneven illumination.
- The original backlight supply voltage remains unknown.
- The maximum permissible backlight current remains unknown.
- The actual power rating of R17 and R18 remains unconfirmed.
- The intended supply voltage for CN1 pin 19 remains unknown.
- Temporary electrical connections introduce additional voltage losses.
- The final backlight current-limiting circuit remains unverified.
- Continuous backlight operation remains unqualified.
- Electronic brightness control remains unimplemented.

### Temperature Sensor

- The exact temperature sensor model remains unconfirmed.
- Temperature calibration remains pending.
- The original temperature compensation implementation remains unknown.
- ESP32 ADC integration remains pending.

### ESP32 Integration

- The passive resistor interface requires further electrical qualification.
- Worst-case logic-level compatibility remains unconfirmed.
- Dynamic signal timing requires additional verification.
- Independent power sequencing requires verification.
- Potential backfeeding during independent power loss requires investigation.
- Startup signal states require further characterization.
- Total operating current remains unknown.
- The current breadboard assembly introduces intermittent contact resistance.

### Firmware

- Complete framebuffer integrity testing remains pending.
- Complete external SRAM integrity testing remains pending.
- Display refresh performance remains uncharacterized.
- Long-term communication reliability remains unverified.
- Automatic communication recovery requires implementation.
- Production-level error handling remains pending.
- The current diagnostic firmware requires further modularization.
- Wireless communication has not yet been integrated.
- The graphical user interface has not yet been implemented.

### Mechanical and Electrical Assembly

- The current hardware uses temporary breadboard connections.
- The perfboard component placement remains incomplete.
- Permanent wiring resistance remains uncharacterized.
- Mechanical mounting remains pending.
- A dedicated PCB has not yet been developed.
- Production qualification remains pending.

---

## Planned

### Hardware Documentation

- Consolidate photographic hardware documentation.
- Document PCB front and rear views.
- Document individual integrated circuits.
- Document original cable connections.
- Document component measurement locations.
- Document the experimental breadboard assembly.
- Document the completed perfboard assembly.
- Complete the reconstruction of the original LCD circuitry.
- Maintain revision-controlled hardware schematics.
- Document the proposed permanent hardware design.

### Perfboard Development

- Complete component placement planning.
- Establish the final ESP32 mounting position.
- Establish access to the ESP32 USB connector.
- Establish LCD connector placement.
- Establish resistor network placement.
- Establish contrast trimmer accessibility.
- Establish power supply connections.
- Plan common ground distribution.
- Plan permanent wiring routes.
- Verify component clearance.
- Assemble the soldered prototype.
- Perform continuity testing before applying power.
- Repeat electrical measurements.
- Repeat controller communication tests.
- Repeat LCD rendering tests.
- Compare breadboard and perfboard operating conditions.

### Electrical Investigation

- Improve temporary electrical connections.
- Verify voltage losses under reproducible conditions.
- Measure total LCD logic current.
- Measure total system current.
- Measure backlight current directly.
- Verify original backlight supply requirements where possible.
- Investigate the internal LED configuration.
- Evaluate backlight temperature characteristics.
- Establish the final backlight current-limiting circuit.
- Complete contrast control characterization.
- Verify the permissible LCD bias voltage range.
- Verify the controller oscillator frequency.
- Investigate remaining unpopulated PCB circuitry.
- Evaluate active logic-level translation for permanent hardware.

### ESP32 Hardware Integration

- Verify worst-case logic-level compatibility.
- Verify independent power sequencing.
- Verify startup signal states.
- Characterize hardware reset timing.
- Investigate signal integrity.
- Verify dynamic bus direction switching.
- Investigate power-loss behavior.
- Evaluate supply decoupling requirements.
- Establish the final electrical interface architecture.

### Firmware Development

- Preserve the functional V0.0.7 diagnostic firmware baseline.
- Separate hardware diagnostics from the display driver.
- Develop a reusable T6963C driver.
- Implement structured controller initialization.
- Implement communication timeout handling.
- Implement controller recovery procedures.
- Verify complete framebuffer addressing.
- Evaluate display refresh performance.
- Implement optimized display memory transfers.
- Implement graphical drawing primitives.
- Implement pixel-level drawing.
- Implement lines, rectangles and circles.
- Implement bitmap rendering.
- Implement additional font support.
- Implement electronic backlight brightness control.
- Investigate electronic contrast adjustment.
- Calibrate the recovered temperature sensor.
- Investigate automatic temperature compensation.
- Integrate the rotary encoder.
- Implement a graphical user interface.
- Implement wireless connectivity.
- Evaluate MQTT integration.
- Evaluate Home Assistant integration.

### Dedicated PCB Development

- Establish final circuit requirements.
- Review logic-level translation requirements.
- Establish power supply architecture.
- Establish connector requirements.
- Verify component footprints.
- Evaluate component availability.
- Establish mechanical dimensions.
- Establish ESP32 antenna clearance requirements.
- Develop the dedicated PCB layout.
- Perform electrical rule checks.
- Perform design rule checks.
- Manufacture an initial PCB prototype.
- Perform electrical and functional validation.

### Validation and Stability

- Perform repeated power-cycle tests.
- Verify ESP32 reset recovery.
- Verify LCD reset recovery.
- Test communication recovery after interrupted transfers.
- Evaluate wireless communication during display operation.
- Monitor total power consumption.
- Monitor temperature-dependent behavior.
- Perform extended stability testing.
- Evaluate continuous backlight operation.
- Document hardware and firmware limitations.
- Establish reproducible validation procedures.

---

## Hardware Revision History

| Revision | Description | Status |
|---|---|---|
| V0.0.1 | Initial experimental hardware test setup | Superseded |
| V0.0.2 | Functional bidirectional breadboard prototype | Verified under bench conditions |
| Future revision | Soldered perfboard prototype | Planned |
| Future revision | Dedicated PCB prototype | Planned |

---

## Firmware Development History

| Build | Development stage | Status |
|---|---|---|
| Initial build | Serial communication and execution test | Verified |
| V0.0.2 | Individual GPIO diagnostics | Verified |
| Intermediate builds | Static control signal and bus diagnostics | Tested |
| V0.0.5 | Write-only LCD communication investigation | Superseded |
| V0.0.7 | Bidirectional controller diagnostics and rendering | Functional |

These identifiers represent internal development builds.

They have not been published as formal firmware releases.

---

## Release History

No formal firmware release has been published.

The project has reached functional standalone LCD operation
using an ESP32 development board.

The current development phase focuses on preserving the
verified prototype, improving the physical assembly and
developing reusable display firmware.

---

## Proposed Firmware Milestones

| Version | Milestone | Status |
|---|---|---|
| 0.0.7 | Functional diagnostic firmware | Achieved internally |
| 0.1.0 | Consolidated hardware diagnostic firmware | In progress |
| 0.2.0 | Reusable T6963C display driver | Planned |
| 0.3.0 | Graphics primitives and bitmap rendering | Planned |
| 0.4.0 | Electronic contrast control investigation | Planned |
| 0.5.0 | Backlight brightness control | Planned |
| 0.6.0 | Temperature sensor integration | Planned |
| 0.7.0 | Rotary encoder and menu system | Planned |
| 0.8.0 | Wireless connectivity and MQTT | Planned |
| 0.9.0 | Stability and integration testing | Planned |
| 1.0.0 | First validated stable release | Planned |

These milestones represent the current development roadmap
and may change as the hardware investigation progresses.

---

## Versioning Policy

- Hardware and firmware maintain independent revision identifiers.
- MAJOR versions indicate incompatible changes to established interfaces.
- MINOR versions introduce backwards-compatible functionality.
- PATCH versions contain backwards-compatible bug fixes.
- Versions below 1.0.0 represent initial development.
- Experimental firmware builds may be identified using pre-release labels.
- Internal development builds do not automatically constitute published releases.
- Hardware revisions identify documented electrical or mechanical changes.

---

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

### Hardware Schematics

- [Hardware Test Setup V0.0.2 – PDF](hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.pdf)
- [Hardware Test Setup V0.0.2 – PNG](hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.png)

### Firmware

- [PlatformIO Configuration](firmware/Nely_ESP32/platformio.ini)
- [GPIO Definitions](firmware/Nely_ESP32/include/pins.h)
- [Diagnostic Firmware](firmware/Nely_ESP32/src/main.cpp)

### Electrical Measurement Records

- [Continuity Measurements](measurements/continuity/continuity.csv)
- [Voltage Measurements](measurements/voltage/voltage.csv)
- [Resistance Measurements](measurements/resistance/resistance.csv)
- [Current Measurements](measurements/current/current.csv)

---

**Project investigation started:** 2026-12-26

**Last updated:** 2027-01-01

**Current hardware revision:** V0.0.2

**Current firmware build:** V0.0.7

**Project status:** Active development

**Current milestone:** Functional prototype consolidation and further firmware development

**Production readiness:** Not qualified