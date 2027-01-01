# Hardware Analysis

## 1. Overview

This document describes the hardware investigation, electrical
reconstruction and functional verification of the Nely Tech
NT-G2401281A-FFSESW-NY graphical LCD module.

The display was recovered without its original host controller,
electrical schematics or complete manufacturer documentation.

The initial objective was to reconstruct the electrical architecture
and establish the requirements for standalone operation using an
ESP32 microcontroller.

The investigation has successfully established:

- Display controller identification
- External memory identification
- Connector pin assignment
- Logic supply requirements
- Internal negative voltage generation
- LCD contrast control
- LED backlight operation
- Hardware reset requirements
- Bidirectional parallel communication
- Display memory access
- Text rendering
- Graphical rendering

A functional breadboard prototype has been assembled and tested.

The investigation continues with the development of a soldered
perfboard prototype, additional peripheral integration and
long-term stability testing.

---

## 2. Display Identification

| Parameter | Specification |
|---|---|
| Manufacturer | Nely Tech |
| Model | NT-G2401281A-FFSESW-NY |
| Date marking | 201407A |
| PCB marking | E330731 |
| PCB flammability marking | 94V-0 |
| Display technology | Monochrome graphical LCD |
| Resolution | 240 × 128 pixels |
| Total pixels | 30,720 |
| Controller | Toshiba T6963CFG |
| Interface | 8-bit parallel |
| Communication | Bidirectional |
| External SRAM | 32 KiB |
| Logic supply | 5 V |
| Oscillator marking | 6.00M |
| Backlight | White LED |
| Main connector | CN1 |
| Secondary connector footprint | CN2 |
| Temperature-dependent component | Present |
| External contrast adjustment | Required for tested configuration |
| Internal negative voltage generation | Present |

### 2.1 Hardware Revision

The following revisions represent the current development state.

| Component | Revision |
|---|---|
| ESP32 interface schematic | V0.0.2 |
| Diagnostic firmware | V0.0.7 |
| Hardware implementation | Breadboard prototype |
| Functional validation | 2026-12-31 |
| Perfboard implementation | Layout planning |

The original manufacturer PCB revision has not been conclusively
identified.

The project hardware revision refers exclusively to the
reconstructed ESP32 interface.

---

## 3. Investigation Methodology

The hardware investigation was performed using the following
methods:

- Visual inspection of both PCB sides
- Identification of integrated circuits
- Component marking analysis
- PCB trace inspection
- Continuity measurements
- Resistance measurements
- Semiconductor junction testing
- DC voltage measurements
- Controlled electrical testing
- Comparison with available component datasheets
- ESP32 GPIO verification
- Controller status register analysis
- Display memory write/read verification
- Functional text and graphics testing
- Experimental contrast adjustment
- LED backlight current measurements

### 3.1 Test Equipment

| Equipment | Purpose |
|---|---|
| BENNING MM 3 | Electrical measurements |
| BENNING DUSPOL Digital | Preliminary continuity testing |
| ELEGOO power supply module | External power supply |
| ESP32 DevKit V1 | Host microcontroller |
| Apple MacBook Air | Firmware development |
| Breadboard | Experimental circuits |
| Jumper wires | Temporary electrical connections |
| External resistors | Current limiting and bias testing |
| 10 kΩ potentiometer | Initial contrast experiments |
| 100 kΩ trimmer W104 | Successful contrast adjustment |
| 2N2222A transistor | Hardware reset interface |

### 3.2 Software and Engineering Tools

| Software | Purpose |
|---|---|
| Visual Studio Code | Firmware and documentation development |
| PlatformIO | Firmware compilation and deployment |
| Arduino framework | ESP32 firmware development |
| esptool.py | Microcontroller identification and flashing |
| EasyEDA Pro | Schematic and PCB development |
| Git | Version control |
| GitHub | Project repository |

### 3.3 Verification Classification

The following classifications are used throughout the hardware
documentation.

| Classification | Description |
|---|---|
| Identified | Confirmed through component markings |
| Measured | Confirmed through electrical measurements |
| Verified | Confirmed through functional testing |
| Derived | Calculated from available measurements |
| Probable | Supported by available evidence |
| Unconfirmed | Further investigation required |
| Pending | Testing has not yet been completed |

All measurements apply to the specific hardware sample under
investigation.

---

## 4. PCB Architecture

The display module consists of several functional subsystems.

### 4.1 Functional Block Diagram

```mermaid
flowchart TD
    HOST["ESP32 Host Controller"]
    INTERFACE["Parallel Interface"]
    CTRL["U10 Toshiba T6963CFG"]
    SRAM["U11 External SRAM"]
    CLOCK["X1 6.00M"]
    DRIVERS["U1-U5 LCD Drivers"]
    PANEL["240 x 128 LCD Panel"]

    PSU["External +5 V"]
    NEG["U6 and U7 Charge Pumps"]
    BIAS["U9 and LCD Bias Network"]
    CONTRAST["External Contrast Adjustment"]
    LED["LED Backlight"]
    TEMP["Temperature-dependent Component"]

    HOST <--> INTERFACE
    INTERFACE <--> CTRL
    CTRL <--> SRAM
    CLOCK --> CTRL
    CTRL --> DRIVERS
    DRIVERS --> PANEL

    PSU --> CTRL
    PSU --> SRAM
    PSU --> NEG
    PSU --> LED

    NEG -->|VEE| CONTRAST
    CONTRAST -->|V0| BIAS
    NEG --> BIAS
    BIAS --> DRIVERS

    TEMP -.->|Future integration| HOST
```

The block diagram represents the reconstructed functional
architecture.

Individual internal signal paths remain subject to further
verification.

### 4.2 Main Integrated Circuits

| Reference | Component | Function | Status |
|---|---|---|---|
| U1 | AVANT SDN8080G | LCD driver | Identified |
| U2 | AVANT SDN8080G | LCD driver | Identified |
| U3 | AVANT SDN8080G | LCD driver | Identified |
| U4 | AVANT SDN8080G | LCD driver | Identified |
| U5 | AVANT SDN8080G | LCD driver | Identified |
| U6 | JRC 7660 | Charge-pump converter | Identified |
| U7 | JRC 7660 | Charge-pump converter | Identified |
| U8 | Unpopulated | Optional circuitry | Unconfirmed |
| U9 | LM324 | Quad operational amplifier | Identified |
| U10 | Toshiba T6963CFG | LCD controller | Identified |
| U11 | Lyontek LY62256SL-70LL | External SRAM | Identified |

Additional component information is documented in
[Component Identification](component-identification.md).

### 4.3 LCD Controller

The Toshiba T6963CFG provides the interface between the external
host microcontroller and the LCD driver circuitry.

Its responsibilities include:

- Display memory management
- Internal character generation
- External character generator support
- Graphics processing
- Display timing
- LCD driver synchronization
- Host communication
- Command processing
- Status register reporting

The controller is connected to external SRAM and an oscillator
circuit using X1.

The controller has been successfully accessed through the
reconstructed ESP32 parallel interface.

Functional testing confirmed:

- Hardware reset response
- Status register access
- Command processing
- Data transmission
- Display memory write operations
- Display memory read operations
- Text mode operation
- Graphics mode operation

### 4.4 Display Memory

A Lyontek LY62256SL-70LL static RAM device provides 32 KiB
of external display memory.

| Parameter | Specification |
|---|---:|
| Organization | 32K × 8 bits |
| Total capacity | 262,144 bits |
| Total capacity | 32,768 bytes |
| Nominal capacity | 32 KiB |
| Access time designation | 70 ns |

A monochrome framebuffer at the native display resolution
requires:

$$
240 \times 128 = 30,720\ pixels
$$

$$
\frac{30,720}{8} = 3,840\ bytes
$$

The available SRAM capacity therefore exceeds the memory required
for a single full-resolution framebuffer.

#### Memory Requirements

| Memory function | Required capacity |
|---|---:|
| Single graphical framebuffer | 3,840 bytes |
| Two graphical framebuffers | 7,680 bytes |
| Text memory at 30 × 16 | 480 bytes |
| Available external SRAM | 32,768 bytes |

The available memory provides capacity for additional graphical
pages, custom character generation and future display functions.

These additional functions have not yet been implemented.

#### Validated Diagnostic Memory Layout

| Memory area | Start address | End address | Size |
|---|---|---|---:|
| Text memory | 0x0000 | 0x01DF | 480 bytes |
| Diagnostic test area | 0x0300 | 0x030F | 16 bytes |
| Graphics memory | 0x0400 | 0x12FF | 3,840 bytes |

The diagnostic firmware successfully verified read and write
operations within the selected test area.

A complete SRAM integrity test remains pending.

### 4.5 Oscillator Circuit

The LCD controller is associated with an oscillator component
designated X1.

| Parameter | Value |
|---|---|
| Reference | X1 |
| Component marking | 6.00M |
| Indicated frequency | 6.00 MHz |
| Actual operating frequency | Unverified |

The oscillator provides the timing reference for controller
operation.

Successful controller communication and visible display output
indicate functional controller timing.

The actual oscillator frequency has not been measured directly.

The relationship between the installed component marking and
the controller datasheet operating limits requires further
investigation.

### 4.6 LCD Driver Circuitry

Five AVANT SDN8080G integrated circuits are installed on the PCB.

These devices form the LCD panel driver stage.

| Reference | Component |
|---|---|
| U1 | AVANT SDN8080G |
| U2 | AVANT SDN8080G |
| U3 | AVANT SDN8080G |
| U4 | AVANT SDN8080G |
| U5 | AVANT SDN8080G |

The driver stage receives timing and display data from the
T6963CFG controller.

The LCD bias circuitry provides the required panel driving
voltage levels.

The successful graphical and text output demonstrates functional
operation of the display driver system.

The exact individual segment and common driver assignments remain
subject to further verification.

---

## 5. Power Supply Architecture

### 5.1 Logic Supply

The display module operates from an external nominal 5 V
logic supply.

| CN1 Pin | Signal | Function |
|---:|---|---|
| 2 | GND | Logic ground |
| 3 | VDD | Positive logic supply |

The logic supply provides power to the controller, external SRAM,
LCD driver circuitry and internal voltage generation circuits.

The ESP32 is independently powered through USB-C.

Both systems share a common ground reference.

### 5.2 Internal Negative Voltage Generation

Two JRC 7660 charge-pump voltage converters are installed at
positions U6 and U7.

Continuity measurements indicate a cascaded voltage conversion
configuration.

Physical voltage measurements confirmed the generation of
multiple negative voltage levels.

| Measurement point | Recorded voltage |
|---|---:|
| Nominal logic supply | +5.0 V |
| U6 output | Approximately −5.0 V |
| U7 output during initial testing | −14.8 V |
| CN1 pin 20 during later testing | −14.2 V |
| CN1 pin 20 under experimental load | −13.67 V |

The measurements were obtained during different operating
conditions.

The output voltage varies with the connected load and the
available logic supply voltage.

The display module is capable of generating its own negative
LCD bias supply.

An external negative voltage generator was therefore unnecessary
for the tested prototype.

### 5.3 Identification of CN1 Pin 20

CN1 pin 20 was originally unpopulated and its function was
initially unknown.

Subsequent electrical measurements identified a negative
voltage of approximately −14.2 V.

The pin was subsequently used as the negative supply source
for the external contrast adjustment circuit.

| Parameter | Result |
|---|---|
| Connector | CN1 |
| Pin | 20 |
| Assigned signal name | VEE |
| Function | Negative voltage output |
| Initial measured voltage | Approximately −14.2 V |
| Functional verification | PASS |

This finding was essential to establishing successful
standalone display operation.

### 5.4 Power Supply Limitations

The following characteristics remain unverified:

- Maximum permissible VEE output current
- Negative voltage regulation under varying loads
- Charge-pump ripple
- Startup behavior
- Temperature-dependent voltage variation
- Long-term voltage stability

The negative voltage output is currently used exclusively
for the external contrast circuit.

It must not be used as a general-purpose negative power supply.

Additional measurements are documented in
[Power Supply Analysis](power-supply.md).

---

## 6. LCD Bias and Contrast Circuitry

### 6.1 Internal Bias Circuit

The LCD bias circuitry consists of:

- LM324 quad operational amplifier
- Resistor divider network
- Probable PNP transistor control stage
- External contrast control input
- Negative voltage generation circuitry
- Filtering capacitors

The total measured resistance of the investigated main bias
resistor network is approximately 26.8 kΩ.

The external contrast control input is connected to CN1 pin 4
through a 2.2 kΩ resistor.

The exact internal transfer characteristics of the bias
control circuit remain partially reconstructed.

### 6.2 Initial Contrast Experiments

Early investigations evaluated several external configurations
using resistors and potentiometers referenced to ground.

The initial configurations failed to establish sufficient
negative contrast voltage.

During these tests:

- The LCD controller responded to commands.
- The display memory could be written and read.
- The LED backlight operated.
- No readable graphical output was visible.
- Adjusting the initial potentiometer produced no useful output.

A brief visible line was observed during power removal.

This observation provided an indication that the LCD panel
could respond to changing electrical conditions.

It did not independently establish the cause of the missing
display output.

### 6.3 Contrast Voltage Investigation

Following identification of the negative voltage output at
CN1 pin 20, the external contrast circuit was redesigned.

The contrast input was progressively adjusted towards the
negative supply voltage.

| V0 voltage relative to GND | Observation |
|---:|---|
| Approximately +3.21 V | No visible output |
| Approximately 0 V | No visible output |
| Approximately −9.7 V | No visible output |
| Approximately −10.38 V | No visible output |
| Approximately −11.1 V | Faint visible output |
| Approximately −12.4 V | Readable display |

The measurements were recorded during separate experimental
configurations.

### 6.4 Successful External Contrast Circuit

The functional prototype uses the following components.

| Reference | Component | Value |
|---|---|---|
| PR1 | Adjustable trimmer | 100 kΩ |
| R2 | Fixed resistor | 10 kΩ |

Trimmer marking:

```text
W104
```

#### Electrical Connections

| Source | Destination |
|---|---|
| CN1 pin 20 – VEE | R2 |
| R2 | PR1 outer terminal |
| PR1 opposite outer terminal | GND |
| PR1 wiper | CN1 pin 4 – V0 |

```mermaid
flowchart TD
    GND["Common Ground"]
    PR1["PR1 100 kΩ"]
    R2["R2 10 kΩ"]
    VEE["CN1 Pin 20 VEE"]
    V0["CN1 Pin 4 V0"]

    GND --- PR1
    PR1 --- R2
    R2 --- VEE
    PR1 -->|Wiper| V0
```

### 6.5 Established Operating Point

| Parameter | Value |
|---|---:|
| Nominal logic supply | +5 V |
| Internal negative voltage | Approximately −14 V |
| Successful V0 setting | Approximately −12.4 V |
| Text readability | PASS |
| Graphics visibility | PASS |
| Mechanical contrast adjustment | PASS |

At a nominal logic supply of 5 V, the corresponding voltage
difference between VDD and V0 is approximately:

$$
V_{LCD} = V_{DD} - V_0
$$

$$
V_{LCD} = 5.0V - (-12.4V)
$$

$$
V_{LCD} = 17.4V
$$

This is a calculated operating point using the nominal
supply voltage.

The actual voltage difference depends on the simultaneously
measured VDD and V0 values.

The experimentally established operating point applies to
the investigated display sample.

It does not establish a manufacturer-approved operating range.

> [!WARNING]
> Excessive LCD bias voltage may damage the display.
> The maximum permissible voltage difference must be established
> before production use.

### 6.6 Root Cause of the Missing Display Output

Successful controller status and RAM readback tests established
that communication with the LCD controller was functional.

The display remained visually blank until sufficient negative
contrast voltage was applied.

The primary cause of the missing visible display output was
therefore identified as insufficient LCD contrast voltage
under the tested conditions.

The functional operation of the display was established after
adjusting V0 to approximately −12.4 V.

The detailed circuit investigation is documented in
[Contrast Control](contrast-control.md).

---

## 7. LED Backlight

### 7.1 Physical Connections

The display incorporates a white LED backlight with separate
factory-installed supply wires.

| Wire | Function |
|---|---|
| Red | LED_A |
| Black | LED_K |

The backlight can be operated independently of the display
controller logic.

### 7.2 Alternative Backlight Connection

CN1 pin 19 was identified as an alternative backlight supply
connection.

The connection is associated with two onboard resistors.

| PCB reference | Resistance |
|---|---:|
| R17 | 15 Ω |
| R18 | 15 Ω |

The two resistors form a parallel combination.

$$
R_{EQ} = \frac{15 \times 15}{15+15}
$$

$$
R_{EQ} = 7.5\ \Omega
$$

Resistance measurements between CN1 pin 19 and the LED anode
were consistent with this connection.

CN1 pin 19 remains unconnected in the current ESP32 prototype.

### 7.3 Current Prototype Configuration

The final breadboard configuration uses the separate backlight
connection wires.

| Component | Connection |
|---|---|
| External +5 V | R1 |
| R1 | 10 Ω series resistor |
| LED_A | R1 output |
| LED_K | Common ground |
| CN1 pin 19 | Unconnected |

The external resistor R1 belongs to the reconstructed ESP32
interface schematic.

The internal R17 and R18 resistors belong to the original
display PCB.

### 7.4 Experimental Measurements

The following measurements were recorded during direct
backlight cable testing.

| External resistance | LED voltage | Estimated current |
|---:|---:|---:|
| 100 Ω | 2.84 V | 21.6 mA based on nominal supply |
| 20 Ω | 3.38 V | 46 mA based on resistor measurement |
| 10 Ω | 3.60 V | 61 mA based on resistor measurement |

The current through the 10 Ω resistor was derived from a
measured voltage drop of approximately 0.610 V.

$$
I = \frac{0.610V}{10\ \Omega}
$$

$$
I = 0.061A
$$

$$
I = 61mA
$$

The corresponding resistor power dissipation is:

$$
P = I^2 \times R
$$

$$
P = 0.061^2 \times 10
$$

$$
P \approx 37.21mW
$$

These measurements represent experimental operating conditions.

The measured LED voltage and resistor voltage do not account
for the complete nominal 5 V supply voltage.

The remaining voltage difference requires additional investigation
with improved wiring and simultaneous measurements.

### 7.5 Illumination Uniformity

Uneven illumination was observed during backlight testing.

One section of the display appeared darker than the other.

Potential causes include:

- LED aging
- Unequal current distribution
- Optical diffuser degradation
- Mechanical damage
- Internal connection resistance
- Differences between LED strings

The exact cause remains unconfirmed.

The permissible continuous backlight current also remains
subject to further verification.

See [Backlight Analysis](backlight.md).

---

## 8. Temperature-Dependent Component

### 8.1 Physical Identification

A separate electrically isolated cable pair enters the display
assembly beneath an encapsulated area.

The wires are independent of the LED backlight connections.

| Schematic pin | Signal | Wire |
|---:|---|---|
| 23 | TEMP_R | Red |
| 24 | TEMP_B | Black |

These pin numbers are additional schematic symbol identifiers.

They are not part of the 20-position CN1 connector.

### 8.2 Electrical Observations

The investigated component exhibited a resistance of approximately
1.92 kΩ during an initial measurement.

An increase in resistance was observed when the component was
heated.

The observed behavior is consistent with a positive temperature
coefficient sensor.

### 8.3 Possible Component Identification

A silicon temperature sensor from the KTY81 family is considered
a possible candidate.

The KTY81/210 is one potential match based on the approximate
resistance range and observed temperature behavior.

The exact component type has not been confirmed.

### 8.4 Potential Original Function

Possible applications include:

- LCD temperature monitoring
- Automatic LCD contrast compensation
- Display temperature protection
- Environmental temperature measurement

The original host implementation is unavailable.

The intended function therefore remains unconfirmed.

### 8.5 Current Integration Status

The temperature-dependent component remains electrically
disconnected from the ESP32 prototype.

Future investigation will include:

- Resistance measurements at known temperatures
- Resistance-versus-temperature characterization
- Sensor identification
- ADC interface development
- Calibration
- Evaluation of automatic contrast compensation

See [Temperature Sensor](temperature-sensor.md).

---

## 9. Connector Architecture

### 9.1 CN1 – Primary Host Interface

CN1 is the primary host interface.

The PCB provides 20 connector positions, of which 18 were
populated in the original installation.

The reconstructed interface provides:

- Logic power supply
- Frame ground
- Contrast control
- Negative voltage output
- Eight bidirectional data lines
- Host control signals
- Hardware reset
- Font selection
- Alternative backlight supply

### 9.2 CN1 Pin Assignment

| Pin | Signal | Function | Prototype connection |
|---:|---|---|---|
| 1 | FG | Frame ground | Unconnected |
| 2 | GND | Logic ground | Common GND |
| 3 | VDD | Logic supply | External +5 V |
| 4 | V0 | Contrast input | PR1 wiper |
| 5 | WR_N | Write enable | ESP32 D18 via R23 |
| 6 | RD_N | Read enable | ESP32 D4 via R5 |
| 7 | CE_N | Chip enable | ESP32 D19 via R24 |
| 8 | C_D | Command / Data | ESP32 D21 via R25 |
| 9 | RESET_N | Hardware reset | External Q1 collector |
| 10 | D0 | Data bit 0 | ESP32 D13 |
| 11 | D1 | Data bit 1 | ESP32 D14 |
| 12 | D2 | Data bit 2 | ESP32 D25 |
| 13 | D3 | Data bit 3 | ESP32 D26 |
| 14 | D4 | Data bit 4 | ESP32 D27 |
| 15 | D5 | Data bit 5 | ESP32 D32 |
| 16 | D6 | Data bit 6 | ESP32 D33 |
| 17 | D7 | Data bit 7 | ESP32 D23 |
| 18 | FS1 | Font selection | GND |
| 19 | BL_IN | Alternative backlight input | Unconnected |
| 20 | VEE | Negative voltage output | Contrast circuit |

All eight data lines are connected through the external
resistor interface described in Section 10.

### 9.3 Connector Orientation

When viewing the rear side of the display PCB with CN1
positioned at the bottom:

- Pin 1 is located on the right.
- Pin 20 is located on the left.

Connector orientation must be verified before applying power.

### 9.4 CN2 – Secondary Connector Footprint

CN2 is an unpopulated 20-position connector footprint.

Continuity measurements confirmed parallel connections
between CN1 and CN2 for the following pins:

| CN1 | CN2 | Signal | Result |
|---:|---:|---|---|
| 2 | 2 | GND | Verified |
| 3 | 3 | VDD | Verified |
| 4 | 4 | V0 | Verified |

The remaining CN2 connections have not yet been individually
verified.

CN2 remains unused in the current prototype.

The complete connector investigation is documented in
[Connector Pinout](pinout.md).

---

## 10. ESP32 Electrical Interface

### 10.1 Host Controller

The reconstructed display interface uses an ESP32 DevKit V1
with 30 header pins.

| Parameter | Value |
|---|---|
| Processor | ESP32-D0WD-V3 |
| Silicon revision | v3.1 |
| CPU frequency | 240 MHz |
| Flash | 4 MB |
| Logic voltage | 3.3 V |
| USB interface | CP2102 |
| Development framework | Arduino |
| Development environment | PlatformIO |

### 10.2 Interface Requirements

| Function | GPIO count |
|---|---:|
| Bidirectional data bus | 8 |
| Write enable | 1 |
| Read enable | 1 |
| Chip enable | 1 |
| Command / Data | 1 |
| Hardware reset | 1 |
| **Total** | **13** |

### 10.3 Bidirectional Data Bus

Each data line uses a passive resistor network consisting of:

- 5 kΩ series resistance
- 10 kΩ pull-down resistance on the ESP32 side

The resistor network reduces the LCD output voltage during
read operations.

| Data signal | Series resistor | Pull-down resistor |
|---|---|---|
| D0 | R7 | R8 |
| D1 | R9 | R10 |
| D2 | R11 | R12 |
| D3 | R14 | R13 |
| D4 | R16 | R15 |
| D5 | R18 | R17 |
| D6 | R20 | R19 |
| D7 | R22 | R21 |

The theoretical voltage divider output for a 5 V input is:

$$
V_{OUT} = 5.0V \times \frac{10}{5+10}
$$

$$
V_{OUT} \approx 3.33V
$$

Measured ESP32 input HIGH levels during LCD status readback
were approximately 3.04 V on the tested HIGH data lines.

Successful bidirectional communication was verified through
controller status and display memory testing.

The passive interface remains an experimental solution.

Worst-case voltage margins, signal integrity and independent
power sequencing require additional verification.

### 10.4 Control Signals

| Signal | ESP32 | Resistance | Reference |
|---|---|---:|---|
| WR_N | D18 | 1 kΩ | R23 |
| RD_N | D4 | 1 kΩ | R5 |
| CE_N | D19 | 1 kΩ | R24 |
| C_D | D21 | 1 kΩ | R25 |

RD_N additionally uses a 10 kΩ pull-up resistor R6 connected
to the ESP32 3.3 V supply.

The control signal assignments were verified through static
voltage measurements and functional controller communication.

### 10.5 Hardware Reset Interface

An external 2N2222A NPN transistor provides the hardware reset
interface between the ESP32 and LCD module.

| Component | Value |
|---|---|
| Q1 | 2N2222A |
| R3 | 1 kΩ |
| R4 | 100 kΩ |

The external transistor inverts the ESP32 reset control signal.

| ESP32 D22 | LCD RESET_N | Measured voltage |
|---|---|---:|
| HIGH | LOW – Reset active | 0.04 V |
| LOW | HIGH – Normal operation | 4.88 V |

The external reset transistor is independent of the original
onboard transistor designated Q1.

### 10.6 Logic-Level Conversion Development

The initial hardware concept proposed two SN74HCT245 octal
bus transceivers for write-only communication.

The current breadboard implementation uses passive resistor
networks and an external reset transistor.

No SN74HCT245 devices are installed.

A future PCB revision may introduce active bidirectional
level translation after further electrical evaluation.

See [ESP32 Integration](esp32-integration.md).

---

## 11. Controller Communication Verification

### 11.1 Status Register

The controller status register was successfully read using
the ESP32 diagnostic firmware.

Recorded status values included:

```text
0x23 = 00100011
0xA3 = 10100011
0x2B = 00101011
```

All three recorded values contain:

```text
STA0 = 1
STA1 = 1
```

These bits indicate readiness for normal command and data
operations.

### 11.2 Repeated Status Scan

A repeated status scan was performed using 20 consecutive
read operations.

```text
Ready    : 20 / 20
All LOW  : 0 / 20
All HIGH : 0 / 20
Other    : 0 / 20
```

Result: **PASS**

### 11.3 Display RAM Verification

The diagnostic firmware performed a write/read test using
16 different data patterns.

| Parameter | Value |
|---|---|
| Start address | 0x0300 |
| End address | 0x030F |
| Tested memory locations | 16 |
| Successful comparisons | 16 |
| Failed comparisons | 0 |

Test pattern sequence:

```text
00 FF AA 55
01 02 04 08
10 20 40 80
0F F0 33 CC
```

Final diagnostic output:

```text
PASS: 16 / 16
FAIL: 0 / 16
Final status: 0x2B

RAM TEST SUCCESSFUL
```

The successful test demonstrates functional operation of:

- All eight data bits
- Address pointer commands
- Display memory write operations
- Display memory read operations
- Read enable control
- Write enable control
- Chip enable control
- Command and data selection

The test does not establish complete integrity of the
entire external SRAM.

---

## 12. Display Rendering Verification

### 12.1 Font Configuration

The display uses the following hardware font configuration.

| Signal | State |
|---|---|
| FS0 | LOW |
| FS1 | LOW |

The resulting character format is 8 × 8 pixels.

| Parameter | Value |
|---|---:|
| Horizontal resolution | 240 pixels |
| Vertical resolution | 128 pixels |
| Character width | 8 pixels |
| Character height | 8 pixels |
| Text columns | 30 |
| Text rows | 16 |
| Character positions | 480 |
| Graphics bytes per row | 30 |

### 12.2 Text Mode

Text mode was successfully verified using the internal
character generator of the Toshiba T6963CFG.

The displayed text became readable after establishing the
required negative contrast voltage.

Result: **PASS**

### 12.3 Graphics Mode

Graphics mode was successfully verified using the custom
diagnostic firmware.

The display responded to graphical memory updates after
successful contrast adjustment.

Result: **PASS**

### 12.4 Remaining Rendering Tests

The following comprehensive tests remain outstanding:

- Individual pixel addressing
- Full-screen border verification
- Horizontal line verification
- Vertical line verification
- Systematic checkerboard verification
- Missing row detection
- Missing column detection
- Full-screen refresh performance
- Repeated framebuffer updates
- Extended display operation

---

## 13. Unpopulated PCB Components

Several component footprints are unpopulated on the investigated
display PCB.

These include:

- U8
- Q2
- D1
- L1
- C10
- C11 to C14
- Several optional resistor positions
- Configuration solder jumpers

Their presence suggests that the PCB may support alternative
hardware configurations or display variants.

The combination of an unpopulated integrated circuit, diode,
inductor and associated capacitors may indicate an optional
switching voltage converter circuit.

This interpretation remains unconfirmed.

No components have been installed in these positions during
the current investigation.

The existing populated hardware supports standalone display
operation without modification of these optional circuits.

---

## 14. Hardware Investigation History

The following table summarizes the major investigation stages.

| Stage | Investigation | Result |
|---:|---|---|
| 1 | Visual PCB inspection | Completed |
| 2 | Integrated circuit identification | Completed |
| 3 | Main connector reconstruction | Completed |
| 4 | Logic supply identification | PASS |
| 5 | Negative voltage generation | PASS |
| 6 | Bias resistor network investigation | Completed |
| 7 | Initial contrast experiments | Insufficient contrast |
| 8 | Backlight investigation | PASS |
| 9 | Temperature-dependent component investigation | Partially completed |
| 10 | ESP32 development environment | PASS |
| 11 | GPIO verification | PASS |
| 12 | Hardware reset development | PASS |
| 13 | Write-only communication experiments | No visible output |
| 14 | Bidirectional interface development | PASS |
| 15 | Controller status verification | PASS |
| 16 | Display RAM verification | PASS |
| 17 | Identification of CN1 pin 20 | PASS |
| 18 | Negative contrast adjustment | PASS |
| 19 | Visible text output | PASS |
| 20 | Visible graphics output | PASS |
| 21 | Updated hardware schematic V0.0.2 | Completed |
| 22 | Perfboard prototype development | In progress |

---

## 15. Electrical Findings

| Investigation | Result |
|---|---|
| Logic supply identification | Verified |
| Controller identification | Verified |
| SRAM identification | Verified |
| Main connector reconstruction | Verified for tested functions |
| Secondary connector reconstruction | Partially verified |
| Digital interface | Verified |
| Negative voltage generation | Verified |
| Negative voltage output at CN1 pin 20 | Verified |
| Bias resistor network | Measured |
| External contrast circuit | Verified |
| Readable contrast operating point | Verified |
| Backlight operation | Verified |
| Maximum continuous LED current | Unconfirmed |
| Backlight illumination uniformity | Under investigation |
| Temperature-dependent resistance | Verified |
| Exact temperature sensor type | Unconfirmed |
| ESP32 GPIO operation | Verified |
| External reset transistor | Verified |
| Bidirectional controller communication | Verified |
| Controller status register | Verified |
| Display RAM read/write | Verified in selected test area |
| Text rendering | Verified |
| Graphics rendering | Verified |
| Complete pixel matrix integrity | Pending |
| Long-term stability | Pending |
| Production PCB qualification | Pending |

---

## 16. Hardware Development Roadmap

### 16.1 Stage 1 – Breadboard Prototype

Status: **Completed**

The breadboard prototype established:

- Functional ESP32 communication
- Bidirectional display access
- Hardware reset
- Controller status polling
- Display memory access
- Contrast adjustment
- Text and graphics rendering
- LED backlight operation

### 16.2 Stage 2 – Perfboard Prototype

Status: **In progress**

The next hardware development stage uses a soldered
individual-pad perfboard.

| Parameter | Specification |
|---|---|
| Board dimensions | 90 × 70 mm |
| Grid pitch | 2.54 mm |
| Pad arrangement | Individual isolated pads |
| Columns | 31 |
| Rows | 26 |
| Main grid positions | 806 |
| Design software | EasyEDA Pro |
| PCB document | 02-Perfboard-Prototype |

Objectives:

- Replace temporary breadboard wiring
- Reduce contact resistance
- Improve mechanical stability
- Improve measurement reproducibility
- Simplify continued firmware development
- Establish a reliable hardware reference

### 16.3 Stage 3 – Dedicated PCB

Status: **Planned**

The dedicated PCB design will be developed after successful
validation of the soldered prototype.

The design should include:

- Defined power distribution
- Local supply decoupling
- Verified logic-level translation
- Hardware reset circuitry
- External contrast adjustment
- Controlled LED backlight operation
- Temperature sensor interface
- Accessible measurement points
- Defined connector orientation
- Mechanical mounting provisions

### 16.4 Stage 4 – Extended Hardware Integration

Status: **Planned**

Potential additional functions include:

- Rotary encoder integration
- Temperature monitoring
- Automatic contrast compensation
- PWM backlight control
- Wireless communication
- MQTT integration
- Home Assistant integration

---

## 17. Outstanding Investigations

### 17.1 Electrical Characterization

- [ ] Determine the permissible LCD bias voltage range.
- [ ] Characterize the negative voltage output under load.
- [ ] Measure charge-pump ripple.
- [ ] Verify the actual oscillator frequency.
- [ ] Verify signal rise and fall times.
- [ ] Verify worst-case logic-level compatibility.
- [ ] Investigate independent power sequencing.
- [ ] Evaluate active bidirectional level translation.
- [ ] Verify supply decoupling requirements.

### 17.2 Display Investigation

- [ ] Verify complete pixel matrix integrity.
- [ ] Identify individual LCD driver assignments.
- [ ] Perform a complete SRAM integrity test.
- [ ] Measure graphical refresh performance.
- [ ] Investigate temperature-dependent contrast behavior.
- [ ] Perform long-term display stability testing.

### 17.3 Backlight Investigation

- [ ] Determine permissible continuous backlight current.
- [ ] Investigate uneven illumination.
- [ ] Verify voltage drops using permanent wiring.
- [ ] Measure backlight temperature during extended operation.
- [ ] Develop PWM brightness control.
- [ ] Evaluate constant-current operation.

### 17.4 Temperature Sensor Investigation

- [ ] Identify the temperature-dependent component.
- [ ] Record resistance at known temperatures.
- [ ] Establish a resistance-versus-temperature curve.
- [ ] Develop an ESP32 ADC measurement circuit.
- [ ] Perform calibration.
- [ ] Evaluate automatic contrast compensation.

### 17.5 Hardware Development

- [ ] Complete perfboard layout.
- [ ] Assemble soldered prototype.
- [ ] Repeat all electrical measurements.
- [ ] Repeat controller communication tests.
- [ ] Repeat display RAM tests.
- [ ] Perform extended stability testing.
- [ ] Develop dedicated PCB.
- [ ] Qualify the final hardware design.

---

## 18. Related Documentation

### Hardware Investigation

- [Component Identification](component-identification.md)
- [Connector Pinout](pinout.md)
- [Power Supply Analysis](power-supply.md)
- [Contrast Control](contrast-control.md)
- [Backlight Analysis](backlight.md)
- [Temperature Sensor](temperature-sensor.md)
- [ESP32 Integration](esp32-integration.md)
- [Test Results](test-results.md)

### Hardware Schematics

- [Hardware Test Setup V0.0.2 – PDF](../hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.pdf)
- [Hardware Test Setup V0.0.2 – PNG](../hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.png)

### Firmware

- [PlatformIO Configuration](../firmware/Nely_ESP32/platformio.ini)
- [GPIO Definitions](../firmware/Nely_ESP32/include/pins.h)
- [Diagnostic Firmware](../firmware/Nely_ESP32/src/main.cpp)

### External References

- [Toshiba T6963CFG Datasheet](https://www.ims-refacciones-industriales.com/datasheet/T6963CFG.pdf)
- [Espressif ESP32 Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf)
- [Espressif ESP32 GPIO Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html)
- [PlatformIO](https://platformio.org/)

---

## 19. Conclusion

The hardware investigation successfully established standalone
operation of the recovered Nely NT-G2401281A-FFSESW-NY
graphical LCD module.

The original host controller and manufacturer-specific electrical
schematics were unavailable during the investigation.

The reconstructed ESP32 interface successfully demonstrated:

- Hardware reset
- Bidirectional parallel communication
- Controller status polling
- Display memory write and read operations
- Text rendering
- Graphics rendering
- Adjustable contrast
- LED backlight operation

The identification of CN1 pin 20 as the internal negative
voltage output was essential to achieving visible display output.

A readable contrast operating point was established at
approximately −12.4 V on CN1 pin 4.

The existing breadboard prototype provides a functional reference
for continued hardware and firmware development.

Further investigation will focus on electrical qualification,
temperature compensation, backlight control, communication
performance and long-term reliability.

All electrical findings apply exclusively to the investigated
hardware sample unless independently confirmed for additional
display modules.

---

**Hardware revision:** V0.0.2<br>
**Firmware revision:** V0.0.7<br>
**Investigation status:** Functional hardware prototype verified<br>
**Production qualification:** Pending<br>
**Last updated:** 2026-12-31