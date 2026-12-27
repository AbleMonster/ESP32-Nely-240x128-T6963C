# Changelog

All notable changes to the ESP32-Nely-240x128-T6963C project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

Future firmware releases will follow [Semantic Versioning](https://semver.org/).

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

#### Connector Reconstruction

- Reconstructed the primary CN1 connector pin assignment.
- Verified all eight parallel data lines.
- Verified the digital control signals.
- Verified hardware reset connectivity.
- Verified logic supply and ground connections.
- Identified the separate frame ground connection.
- Verified font selection configuration.
- Partially verified the alternative CN2 connector footprint.
- Documented PCB continuity test points.

#### Power Supply

- Verified operation with an external 5 V logic supply.
- Reconstructed the cascaded negative voltage generation circuitry.
- Verified approximately −5 V at the first inverter output.
- Verified −14.8 V at the second inverter output.
- Documented the theoretical voltage conversion architecture.
- Identified the effective supply voltage of the second converter.
- Investigated negative supply response under changing load conditions.
- Documented potential power sequencing requirements.

#### LCD Bias and Contrast Control

- Identified the external contrast control input at CN1 pin 4.
- Reconstructed the transistor-based bias control signal path.
- Verified the 2.19 kΩ base resistor.
- Verified the 26.8 kΩ LCD bias resistor network.
- Identified the controlled negative supply connection of the LM324.
- Performed semiconductor junction measurements.
- Recorded the floating contrast input operating condition.
- Performed a controlled 100 kΩ pull-down experiment.
- Verified an increase in bias network voltage from approximately 0.15 V to 4.27 V.
- Documented the unresolved floating-input voltage discrepancy.

#### LED Backlight

- Identified the external LED backlight cable pair.
- Verified LED anode and cathode connections.
- Identified two parallel 15 Ω onboard resistors.
- Verified the equivalent resistance of 7.5 Ω.
- Investigated the active current path.
- Verified external current-limited backlight operation.
- Recorded LED forward voltage characteristics.
- Calculated experimental LED operating currents.
- Established a preliminary operating point of 21.6 mA.
- Investigated uneven illumination.
- Verified electrical continuity between opposite backlight terminals.

#### Temperature Sensor

- Identified an additional electrically separate cable pair.
- Measured approximately 1.92 kΩ at ambient temperature.
- Verified a positive temperature coefficient.
- Identified the KTY81/210 and KTY81/220 as possible candidates.
- Documented reference resistance characteristics.
- Prepared an experimental ESP32 ADC measurement concept.
- Documented potential automatic contrast compensation.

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
- Established unique test identifiers.
- Established evidence classification criteria.
- Established the initial technical investigation roadmap.

#### Repository

- Created the initial repository structure.
- Added project-specific Git exclusions.
- Prepared directories for hardware documentation.
- Prepared directories for electrical measurement records.
- Prepared directories for photographic documentation.
- Prepared directories for firmware development.
- Prepared directories for hardware and stability tests.
- Added this changelog.

### Initial Investigation Baseline

| Category | Status |
|---|---|
| Hardware identification | Substantially completed |
| Digital connector reconstruction | Completed |
| Internal power supply | Verified |
| Negative voltage generation | Verified |
| LCD bias network | Verified |
| Contrast control | Partially verified |
| LED backlight | Operational |
| Temperature sensor | Partially identified |
| ESP32 interface design | Preliminary |
| Firmware development | In progress |
| Display communication | Pending |
| Graphical rendering | Pending |
| Stability testing | Pending |

### Known Issues

- The nominal LCD operating voltage remains unknown.
- The intended external contrast control circuit remains unknown.
- Floating contrast input measurements contain a polarity discrepancy.
- The LED backlight exhibits uneven illumination.
- The maximum permissible backlight current remains unknown.
- The exact temperature sensor model remains unconfirmed.
- The installed frequency reference carries a marking above the published controller oscillator specification.
- The actual controller oscillator frequency has not been measured.
- The individual LM324 amplifier channels require further verification.
- ESP32 logic-level conversion and power sequencing require physical validation.
- Successful graphical communication has not yet been demonstrated.

### Planned

- Add structured electrical measurement records in CSV format.
- Add photographic hardware documentation.
- Integrate the initial ESP32 test firmware into the repository.
- Establish a reproducible firmware build environment.
- Verify ESP32 GPIO operation.
- Validate the level conversion circuitry.
- Establish functional LCD controller communication.
- Render the first graphical test image.
- Complete contrast control characterization.
- Calibrate the recovered temperature sensor.
- Implement electronic backlight control.
- Perform extended stability testing.

---

## Release History

No firmware release has been published.

The project is currently in the hardware investigation and initial development phase.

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

These milestones represent the current development roadmap and may change as the hardware investigation progresses.

## Versioning Policy

- MAJOR versions indicate incompatible changes to established interfaces.
- MINOR versions introduce functionality.
- PATCH versions contain compatible corrections and bug fixes.
- Versions below 1.0.0 represent initial development.
- Experimental firmware builds may be identified using pre-release labels.

## Related Documentation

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

---

Project investigation started on 26 December 2026.