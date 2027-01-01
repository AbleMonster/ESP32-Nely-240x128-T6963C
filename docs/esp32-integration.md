# ESP32 Integration

## 1. Overview

This document describes the integration of the Nely Tech
NT-G2401281A-FFSESW-NY graphical LCD module with an ESP32 DevKit V1.

The display uses a Toshiba T6963CFG controller and an
8-bit parallel host interface.

The hardware interface has been successfully implemented and tested
on a breadboard using a custom diagnostic firmware.

The current implementation supports:

- Bidirectional 8-bit parallel communication
- Hardware reset
- Controller status register polling
- Display RAM write and read operations
- Text mode
- Graphics mode
- Adjustable LCD contrast
- External LED backlight operation
- Serial hardware diagnostics

The current hardware configuration represents a functional
experimental prototype.

Production PCB qualification and extended stability testing
remain outstanding.

---

## 2. Integration Status

| Task | Status |
|---|---|
| ESP32 development board selection | Completed |
| Display connector reconstruction | Completed |
| GPIO assignment | Completed |
| Development environment installation | Completed |
| Firmware compilation | PASS |
| Firmware upload | PASS |
| Serial communication | PASS |
| GPIO output verification | PASS |
| Physical interface assembly | Completed |
| Hardware reset | PASS |
| Bidirectional communication | PASS |
| Controller status register read | PASS |
| Display RAM write/read test | PASS |
| Controller initialization | PASS |
| Text rendering | PASS |
| Graphics rendering | PASS |
| Contrast adjustment | PASS |
| LED backlight operation | PASS |
| Temperature sensor integration | Pending |
| Perfboard prototype | In progress |
| Long-term stability testing | Pending |
| Production PCB design | Pending |

### 2.1 Current Revision Status

| Component | Revision |
|---|---|
| Hardware schematic | V0.0.2 |
| Diagnostic firmware | V0.0.7 |
| Development platform | ESP32 DevKit V1 |
| Display controller | Toshiba T6963CFG |
| Hardware implementation | Breadboard |
| Validation date | 2026-12-31 |

---

## 3. Development Platform

### 3.1 Selected Microcontroller

| Parameter | Specification |
|---|---|
| Development board | ESP32 DevKit V1 |
| PlatformIO board ID | esp32doit-devkit-v1 |
| Header configuration | 30 pins |
| USB connector | USB-C |
| USB serial converter | CP2102 |
| Detected processor | ESP32-D0WD-V3 |
| Silicon revision | v3.1 |
| Processor architecture | Xtensa LX6 |
| CPU cores | 2 |
| Maximum CPU frequency | 240 MHz |
| Crystal frequency | 40 MHz |
| Flash capacity | 4 MB |
| Logic voltage | 3.3 V |
| Wireless connectivity | Wi-Fi and Bluetooth |
| Development framework | Arduino |
| Display driver | Custom implementation |

### 3.2 Hardware Identification

The following information was obtained using esptool.py
during hardware identification and firmware upload.

```text
Chip is ESP32-D0WD-V3 (revision v3.1)
Features: WiFi, BT, Dual Core, 240MHz
Crystal is 40MHz

Manufacturer: 5e
Device: 4016
Detected flash size: 4MB
Flash voltage set by a strapping pin to 3.3V
```

### 3.3 Platform Selection

The ESP32 was selected because it provides:

- Sufficient bidirectional GPIOs
- Sufficient memory for full framebuffer operation
- Hardware analog-to-digital converters
- Hardware PWM capabilities
- Integrated wireless communication
- Arduino framework support
- PlatformIO compatibility
- Support for future MQTT integration
- Support for future Home Assistant integration

### 3.4 Development Environment

| Component | Configuration |
|---|---|
| Host computer | Apple MacBook Air |
| Host architecture | x86_64 |
| Operating system | macOS |
| Source code editor | Visual Studio Code |
| Development environment | PlatformIO |
| PlatformIO Core | 6.2.0 |
| Espressif32 platform | 6.12.0 |
| Arduino ESP32 Core | 2.0.17 |
| Upload utility | esptool.py 4.9.0 |
| Compiler toolchain | Xtensa ESP32 8.4.0 |
| Version control | Git |
| Repository hosting | GitHub |
| Serial baud rate | 115200 |
| Upload baud rate | 57600 |

### 3.5 Installed PlatformIO Packages

```text
framework-arduinoespressif32
3.20017.241212+sha.dcc1105b

tool-esptoolpy
2.40900.250804

toolchain-xtensa-esp32
8.4.0+2021r2-patch5
```

The package versions above represent the successfully tested
development environment.

---

## 4. Display Interface Architecture

The Toshiba T6963CFG uses an 8080-style parallel host interface.

The original integration concept used write-only communication.

During hardware development, the interface was extended to support
bidirectional communication, allowing direct verification of
controller status and display memory contents.

### 4.1 Required GPIOs

| Signal group | Required GPIOs |
|---|---:|
| Eight-bit bidirectional data bus | 8 |
| Write enable | 1 |
| Read enable | 1 |
| Chip enable | 1 |
| Command / Data | 1 |
| Hardware reset | 1 |
| **Total** | **13** |

### 4.2 Interface Characteristics

| Parameter | Configuration |
|---|---|
| Interface type | Parallel 8080 |
| Data width | 8 bits |
| Communication direction | Bidirectional |
| Read operations | Enabled |
| Write operations | Enabled |
| Status register polling | Enabled |
| Display RAM readback | Enabled |
| Hardware reset | Enabled |
| Font configuration | 8 × 8 |
| Horizontal resolution | 240 pixels |
| Vertical resolution | 128 pixels |
| Text columns | 30 |
| Text rows | 16 |
| Graphics bytes per row | 30 |

### 4.3 Functional Architecture

```mermaid
flowchart TD
    ESP["ESP32 DevKit V1"]
    DATA["8-bit resistor interface"]
    CTRL["Control signal resistors"]
    RESET["2N2222A reset circuit"]
    LCD["Nely LCD / T6963CFG"]
    CONTRAST["Contrast adjustment"]
    LIGHT["LED backlight"]
    PSU["External 5 V supply"]

    ESP <-->|D0-D7| DATA
    DATA <-->|8-bit data| LCD

    ESP -->|WR, RD, CE, C/D| CTRL
    CTRL --> LCD

    ESP -->|D22| RESET
    RESET --> LCD

    LCD -->|VEE| CONTRAST
    CONTRAST -->|V0| LCD

    PSU --> LCD
    PSU --> LIGHT
```

All circuit sections share a common ground reference.

---

## 5. GPIO Assignment

The GPIO assignment supports bidirectional communication while
keeping the primary serial interface available for firmware
development and diagnostics.

### 5.1 GPIO Selection Criteria

The following GPIO categories were excluded from the bidirectional
display data bus:

- Input-only GPIOs
- GPIOs associated with internal flash memory
- Primary serial communication pins
- ESP32 boot strapping pins

The board labels are included to simplify physical assembly
and troubleshooting.

### 5.2 Complete Display Connector Assignment

| CN1 Pin | Signal | ESP32 Board | GPIO | Configuration |
|---:|---|---|---:|---|
| 1 | FG | — | — | Unconnected |
| 2 | GND | GND | — | Common ground |
| 3 | VDD | — | — | External +5 V |
| 4 | V0 | — | — | Contrast input |
| 5 | WR_N | D18 | 18 | Digital output |
| 6 | RD_N | D4 | 4 | Digital output |
| 7 | CE_N | D19 | 19 | Digital output |
| 8 | C_D | D21 | 21 | Digital output |
| 9 | RESET_N | D22 | 22 | Via Q1 |
| 10 | D0 | D13 | 13 | Bidirectional |
| 11 | D1 | D14 | 14 | Bidirectional |
| 12 | D2 | D25 | 25 | Bidirectional |
| 13 | D3 | D26 | 26 | Bidirectional |
| 14 | D4 | D27 | 27 | Bidirectional |
| 15 | D5 | D32 | 32 | Bidirectional |
| 16 | D6 | D33 | 33 | Bidirectional |
| 17 | D7 | D23 | 23 | Bidirectional |
| 18 | FS1 | GND | — | Fixed LOW |
| 19 | BL_IN | — | — | Unconnected |
| 20 | VEE | — | — | Negative voltage output |

> [!IMPORTANT]
> ESP32 board labels and LCD data signal names are independent.
> For example, ESP32 D4 controls RD_N, while LCD D4 is connected
> to ESP32 D27.

### 5.3 GPIO Assignment by Function

| ESP32 Board | GPIO | LCD Signal | CN1 Pin |
|---|---:|---|---:|
| D4 | 4 | RD_N | 6 |
| D13 | 13 | D0 | 10 |
| D14 | 14 | D1 | 11 |
| D18 | 18 | WR_N | 5 |
| D19 | 19 | CE_N | 7 |
| D21 | 21 | C_D | 8 |
| D22 | 22 | RESET_N via Q1 | 9 |
| D23 | 23 | D7 | 17 |
| D25 | 25 | D2 | 12 |
| D26 | 26 | D3 | 13 |
| D27 | 27 | D4 | 14 |
| D32 | 32 | D5 | 15 |
| D33 | 33 | D6 | 16 |

### 5.4 Proposed Peripheral Expansion

| Peripheral | Proposed board pin | GPIO | Function |
|---|---|---:|---|
| Temperature sensor | D34 | 34 | ADC1 input |
| Rotary encoder CLK | D35 | 35 | Digital input |
| Rotary encoder DT | VP | 36 | Digital input |
| Rotary encoder switch | VN | 39 | Digital input |
| Backlight control | TBD | TBD | PWM output |

GPIOs 34, 35, 36 and 39 are input-only pins on the original ESP32.

These pins do not provide internal pull-up or pull-down resistors.

External resistors must be provided where required.

GPIO 4 was originally reserved for backlight PWM control.

It is now permanently assigned to the LCD read enable signal.

A different GPIO must be selected for future backlight control.

All additional peripheral assignments remain provisional.

---

## 6. Logic-Level Compatibility

### 6.1 Electrical Characteristics

The ESP32 operates at 3.3 V logic levels.

The display module and its Toshiba T6963CFG controller operate
from a nominal 5 V supply.

| Parameter | ESP32 | T6963CFG |
|---|---:|---:|
| Nominal logic supply | 3.3 V | 5.0 V |
| Nominal output HIGH | 3.3 V | 5.0 V |
| Controller minimum HIGH input at 5 V | — | 2.8 V |
| Controller maximum LOW input | — | 0.8 V |
| Direct 5 V input compatibility | No | 5 V operation |

The T6963CFG minimum HIGH input voltage is specified as:

$$
V_{IH(min)} = V_{DD} - 2.2V
$$

At a supply voltage of 5 V:

$$
V_{IH(min)} = 5.0V - 2.2V = 2.8V
$$

### 6.2 ESP32 to LCD Communication

Measured ESP32 output HIGH voltage:

$$
V_{OH(measured)} \approx 3.26V
$$

Nominal static margin relative to the controller input threshold:

$$
V_{MARGIN} = 3.26V - 2.8V
$$

$$
V_{MARGIN} = 0.46V
$$

The prototype successfully communicates with the display using
the measured ESP32 output levels.

This calculation is based on the controller input specification.

The complete LCD module may impose additional electrical
requirements.

The successful prototype does not establish a guaranteed
worst-case operating margin.

### 6.3 LCD to ESP32 Communication

The LCD controller can drive the data bus during:

- Status register reads
- Display RAM reads

The ESP32 inputs require protection against excessive voltage.

The current prototype uses a passive resistor divider on each
data line.

### 6.4 Engineering Limitations

The following factors remain relevant:

- LCD supply voltage tolerance
- ESP32 output voltage under load
- Display input characteristics
- Resistor tolerances
- Signal rise and fall times
- Wiring capacitance
- Breadboard contact resistance
- Ground potential differences
- Independent power sequencing
- Electrical interference

The passive interface has been functionally verified on the
existing prototype.

Further electrical qualification is required before production
PCB development.

---

## 7. Data Bus Interface

### 7.1 Implemented Resistor Network

Each of the eight LCD data lines uses:

- One 5 kΩ series resistor
- One 10 kΩ pull-down resistor
- A common ground reference

The 10 kΩ pull-down resistor is connected on the ESP32 side
of the 5 kΩ series resistor.

```mermaid
flowchart LR
    LCD["LCD data pin"]
    SERIES["5 kΩ"]
    NODE(("Junction"))
    ESP["ESP32 GPIO"]
    PULL["10 kΩ"]
    GND["GND"]

    LCD --- SERIES
    SERIES --- NODE
    NODE --- ESP
    NODE --- PULL
    PULL --- GND
```

This circuit is repeated independently for all eight data lines.

### 7.2 Resistor Assignment

| LCD Signal | CN1 | ESP32 | Series 5 kΩ | Pull-down 10 kΩ |
|---|---:|---|---|---|
| D0 | 10 | D13 | R7 | R8 |
| D1 | 11 | D14 | R9 | R10 |
| D2 | 12 | D25 | R11 | R12 |
| D3 | 13 | D26 | R14 | R13 |
| D4 | 14 | D27 | R16 | R15 |
| D5 | 15 | D32 | R18 | R17 |
| D6 | 16 | D33 | R20 | R19 |
| D7 | 17 | D23 | R22 | R21 |

The resistor designators correspond to hardware schematic V0.0.2.

A measured sample of the nominal 5 kΩ resistor was approximately
5.07 kΩ.

### 7.3 Read Operation

During a read operation, the ESP32 data GPIOs are configured
as inputs.

The voltage divider reduces the LCD output voltage.

$$
V_{ESP32} = V_{LCD} \times
\frac{R_{PULLDOWN}}{R_{SERIES}+R_{PULLDOWN}}
$$

Using the nominal resistor values:

$$
V_{ESP32} = 5.0V \times
\frac{10000}{5000+10000}
$$

$$
V_{ESP32} \approx 3.33V
$$

Measured ESP32 input levels during a static LCD status read:

| ESP32 Board Pin | Measured HIGH |
|---|---:|
| D13 | 3.04 V |
| D14 | 3.04 V |
| D32 | 3.04 V |

The measured HIGH levels were sufficient for successful
status register and memory readback tests.

### 7.4 Write Operation

During a write operation, the ESP32 data GPIOs are configured
as outputs.

The ESP32 drives the junction between the series resistor
and the pull-down resistor.

The LCD receives the ESP32 output through the 5 kΩ series resistor.

The write direction does not provide active 3.3 V to 5 V
level translation.

Successful write operations were verified through display
memory readback and visible rendering.

### 7.5 Bus Direction Control

The firmware must ensure that the ESP32 and LCD controller
never actively drive the data bus simultaneously.

A read transaction requires the following sequence:

1. Disable write operations.
2. Deselect the LCD controller.
3. Configure the ESP32 data bus as input.
4. Select command/status or display data.
5. Assert the required read and chip enable signals.
6. Allow sufficient signal settling time.
7. Sample the data bus.
8. Release the read and chip enable signals.
9. Allow the LCD controller to release the bus.
10. Restore the required ESP32 bus direction.

### 7.6 Limitations of the Passive Interface

The resistor network provides voltage division during LCD
read operations and limits current during accidental bus contention.

It does not provide:

- Active level translation
- Galvanic isolation
- Guaranteed power-off protection
- Guaranteed operation across all supply tolerances
- Guaranteed high-speed communication

At an LCD output voltage of 5.5 V, the ideal divider output
would reach approximately 3.67 V.

The voltage divider therefore requires additional assessment
before use in a production design.

### 7.7 Original Level Converter Concept

The initial hardware concept proposed two SN74HCT245
octal bus transceivers.

The proposed architecture used:

- IC1 for eight data signals
- IC2 for control signals
- A 5 V supply
- A fixed ESP32-to-LCD communication direction

This arrangement was intended for write-only communication.

The SN74HCT245 devices were not installed in the current
breadboard prototype.

Future active level translation must support safe bidirectional
communication and appropriate output enable control.

A 5 V SN74HCT245 must not directly drive the ESP32 inputs
during LCD read operations.

---

## 8. Control Signal Interface

### 8.1 Control Signal Assignment

| Signal | CN1 | ESP32 | Series resistor |
|---|---:|---|---|
| WR_N | 5 | D18 | R23 – 1 kΩ |
| RD_N | 6 | D4 | R5 – 1 kΩ |
| CE_N | 7 | D19 | R24 – 1 kΩ |
| C_D | 8 | D21 | R25 – 1 kΩ |
| RESET_N | 9 | D22 | R3 via Q1 |

### 8.2 Write Enable

WR_N is controlled by ESP32 D18 through R23.

| State | Function |
|---|---|
| HIGH | Write disabled |
| LOW | Write enabled when CE_N is LOW |

### 8.3 Read Enable

RD_N is controlled by ESP32 D4 through R5.

R6 provides a 10 kΩ pull-up to the ESP32 3.3 V supply.

The pull-up is connected on the LCD side of R5.

```mermaid
flowchart LR
    ESP["ESP32 D4"]
    R5["R5 1 kΩ"]
    NODE(("Junction"))
    LCD["CN1 Pin 6 RD_N"]
    R6["R6 10 kΩ"]
    VCC["ESP32 3V3"]

    ESP --- R5
    R5 --- NODE
    NODE --- LCD
    NODE --- R6
    R6 --- VCC
```

| Parameter | Measured voltage |
|---|---:|
| RD_N inactive | 3.25 V |
| RD_N active | 0.30 V |
| RD_N inactive after release | 3.25 V |

The original fixed +5 V connection to CN1 pin 6 was removed
when bidirectional communication was implemented.

> [!WARNING]
> CN1 pin 6 must not remain permanently connected to +5 V
> when the ESP32 read control circuit is installed.

### 8.4 Chip Enable

CE_N is controlled by ESP32 D19 through R24.

| State | Function |
|---|---|
| HIGH | Controller deselected |
| LOW | Controller selected |

### 8.5 Command and Data Selection

C_D is controlled by ESP32 D21 through R25.

| State | Function |
|---|---|
| HIGH | Command write or status read |
| LOW | Data write or data read |

### 8.6 Control Signal Measurements

| Test state | WR_N | CE_N | C_D |
|---|---:|---:|---:|
| Idle | 3.26 V | 3.26 V | 0 V |
| Write active | 0 V | 3.26 V | 0 V |
| Chip enable active | 3.26 V | 0 V | 0 V |
| Command selection | 3.26 V | 3.26 V | 3.26 V |
| Return to idle | 3.26 V | 3.26 V | 0 V |

These measurements were obtained during individual static
control signal tests.

The physical breadboard implementation used two parallel
2 kΩ resistors where an equivalent 1 kΩ resistor was required
for WR_N, CE_N and C_D.

$$
R_{EQ} = \frac{2000 \times 2000}{2000+2000}
$$

$$
R_{EQ} = 1000\ \Omega
$$

The schematic represents each equivalent resistance as a
single 1 kΩ resistor.

---

## 9. Hardware Reset Circuit

### 9.1 Circuit Configuration

The display reset input is controlled through an external
2N2222A NPN transistor.

| Component | Value | Function |
|---|---|---|
| Q1 | 2N2222A | Reset switching transistor |
| R3 | 1 kΩ | Base current limitation |
| R4 | 100 kΩ | Base pull-down resistor |

### 9.2 Connections

| Connection | Destination |
|---|---|
| ESP32 D22 | R3 |
| R3 | Q1 base |
| R4 | Q1 base to GND |
| Q1 emitter | Common ground |
| Q1 collector | CN1 pin 9 |

The transistor provides an inverting reset interface.

The external Q1 belongs to the ESP32 interface schematic.

It is independent of the transistor designated Q1 on the
original LCD module PCB.

### 9.3 Reset Logic

| ESP32 D22 | Q1 | LCD RESET_N | Function |
|---|---|---|---|
| LOW | OFF | HIGH | Normal operation |
| HIGH | ON | LOW | Hardware reset |

### 9.4 Measured Reset Levels

| Reset state | Measured voltage |
|---|---:|
| Active | 0.04 V |
| Inactive | 4.88 V |

The measured voltages confirm the operation of the external
reset transistor under the tested conditions.

The LCD reset input is released when Q1 switches off.

### 9.5 Firmware Reset Requirements

The firmware must account for the inverted reset polarity.

```cpp
constexpr uint8_t RESET_ACTIVE   = HIGH;
constexpr uint8_t RESET_INACTIVE = LOW;
```

The reset sequence must provide sufficient time for:

- Power supply stabilization
- LCD oscillator startup
- Controller reset
- Controller recovery
- Bus initialization

---

## 10. Fixed Display Connections

### 10.1 Connector Configuration

| CN1 Pin | Signal | Connection |
|---:|---|---|
| 1 | FG | Unconnected |
| 2 | GND | Common ground |
| 3 | VDD | External +5 V |
| 4 | V0 | PR1 wiper |
| 18 | FS1 | GND |
| 19 | BL_IN | Unconnected |
| 20 | VEE | Contrast circuit via R2 |

### 10.2 Font Selection

FS0 is connected to logic ground on the display PCB.

FS1 is connected to ground through CN1 pin 18.

| Parameter | Value |
|---|---|
| FS0 | LOW |
| FS1 | LOW |
| Character width | 8 pixels |
| Character height | 8 pixels |
| Characters per line | 30 |
| Character rows | 16 |
| Total character positions | 480 |

The native display configuration uses 30 bytes per graphical row.

The diagnostic firmware also provides experimental 40-column
commands.

Changing the software row width alone does not change the
hardware font selection.

### 10.3 Contrast Control

The LCD module generates a negative voltage internally.

This voltage is available through CN1 pin 20.

The successful prototype uses the following external components:

| Component | Value |
|---|---|
| PR1 | 100 kΩ adjustable trimmer |
| Trimmer marking | W104 |
| R2 | 10 kΩ fixed resistor |

| Connection | Destination |
|---|---|
| CN1 pin 20 – VEE | R2 |
| R2 | PR1 outer terminal |
| PR1 opposite outer terminal | GND |
| PR1 wiper | CN1 pin 4 – V0 |

Measured operating values:

| Parameter | Voltage |
|---|---:|
| VEE during initial measurement | Approximately −14.2 V |
| First faint visible output at V0 | Approximately −11.1 V |
| Readable display at V0 | Approximately −12.4 V |

All voltage measurements are referenced to common ground.

The values were recorded during separate measurements.

The experimentally established contrast operating point applies
to the investigated display module.

> [!WARNING]
> VEE and V0 are negative voltage signals.
> They must never be connected directly to ESP32 GPIOs.

See [Contrast Control](contrast-control.md).

### 10.4 Backlight Connections

The backlight is supplied through the separate factory-installed
red and black wires.

| Connection | Function |
|---|---|
| Red wire – LED_A | +5 V through R1 |
| Black wire – LED_K | GND |
| R1 | 10 Ω series resistor |
| CN1 pin 19 | Unconnected |

The backlight operates independently of the ESP32.

The current implementation does not provide automatic brightness
adjustment or PWM control.

See [Backlight Analysis](backlight.md).

---

## 11. Power Supply Architecture

### 11.1 Development Configuration

The prototype uses two independent power sources with a
common ground reference.

| Device | Power source |
|---|---|
| ESP32 DevKit V1 | MacBook USB-C |
| LCD module | External +5 V |
| LCD contrast generator | Internal LCD circuitry |
| LED backlight | External +5 V through R1 |
| RD_N pull-up | ESP32 3V3 output |
| Temperature sensor | Unconnected |

```mermaid
flowchart TD
    MAC["MacBook USB-C"]
    ESP["ESP32 DevKit V1"]
    PSU["ELEGOO power supply"]
    LCD["LCD CN1 Pin 3"]
    R1["R1 10 Ω"]
    LED["Backlight LED_A"]
    RD["RD_N pull-up R6"]
    GND["Common ground"]

    MAC --> ESP
    PSU -->|5 V| LCD
    PSU -->|5 V| R1
    R1 --> LED
    ESP -->|3.3 V| RD

    ESP --- GND
    LCD --- GND
    PSU --- GND
    LED --- GND
```

### 11.2 Common Ground

The following connections share a common ground:

- ESP32 GND
- External power supply GND
- LCD CN1 pin 2
- LCD CN1 pin 18
- LED_K
- Reset transistor emitter
- Data bus pull-down resistors
- Reset base pull-down resistor
- Contrast trimmer ground terminal

The ESP32 VIN connection remains unused.

The external ELEGOO 3.3 V output is currently unused.

The external positive supply rails are kept separate from
the USB-derived ESP32 supply rails.

### 11.3 Power Supply Observations

During early testing, variations in the display supply voltage
were observed.

The experimental setup included:

- Temporary jumper wires
- Breadboard contacts
- Removable resistor connections
- Independent USB and LCD power supplies

Mechanical movement of the test connections affected some
voltage measurements.

A soldered perfboard prototype is planned to reduce these
uncertainties.

### 11.4 Power Sequencing

Independent power sources require further investigation.

Potential operating conditions include:

- ESP32 powered while the LCD is unpowered
- LCD powered while the ESP32 is unpowered
- ESP32 reset during active LCD operation
- USB cable disconnection
- External power supply interruption

The passive resistor interface does not guarantee protection
against backfeeding under all power conditions.

Power sequencing must be verified before permanent deployment.

---

## 12. Startup Signal Requirements

### 12.1 Intended Idle State

| Signal | State | Function |
|---|---|---|
| WR_N | HIGH | Write disabled |
| RD_N | HIGH | Read disabled |
| CE_N | HIGH | Controller deselected |
| C_D | LOW | Defined idle selection |
| RESET_N | HIGH | Normal LCD operation |
| ESP32 D22 | LOW | Reset transistor inactive |
| D0–D7 | LOW | Defined idle bus state |

The data bus direction may change during read operations.

The pull-down resistors provide a defined LOW level when
neither device drives the data bus.

### 12.2 Startup Considerations

The firmware must establish defined control signal states before
starting normal LCD communication.

Further hardware development should address:

- Defined control levels during ESP32 startup
- Defined reset behavior during power-up
- Local supply decoupling
- Prevention of unintended write operations
- Prevention of unintended read operations
- Safe bus direction changes
- Independent power supply sequencing

---

## 13. Firmware Architecture

### 13.1 Current Implementation

The diagnostic firmware uses a custom parallel display interface.

The original development concept proposed the U8g2 graphics library.

The current hardware validation was performed using direct
controller communication through the Arduino framework.

The custom implementation allows independent testing of:

- GPIO assignments
- Data bus direction
- Control signal timing
- Hardware reset
- Controller status
- Display memory
- Text rendering
- Graphical rendering

No external graphics library is required for the implemented
diagnostic functions.

### 13.2 Firmware Structure

```text
firmware/
└── Nely_ESP32/
    ├── platformio.ini
    ├── include/
    │   └── pins.h
    └── src/
        └── main.cpp
```

| File | Purpose |
|---|---|
| `platformio.ini` | Build and upload configuration |
| `include/pins.h` | Hardware pin assignments |
| `src/main.cpp` | Diagnostic firmware |

### 13.3 GPIO Definitions

The following extract represents the hardware assignment.

```cpp
constexpr uint8_t LCD_D0 = 13;
constexpr uint8_t LCD_D1 = 14;
constexpr uint8_t LCD_D2 = 25;
constexpr uint8_t LCD_D3 = 26;
constexpr uint8_t LCD_D4 = 27;
constexpr uint8_t LCD_D5 = 32;
constexpr uint8_t LCD_D6 = 33;
constexpr uint8_t LCD_D7 = 23;

constexpr uint8_t LCD_WR    = 18;
constexpr uint8_t LCD_RD    = 4;
constexpr uint8_t LCD_CE    = 19;
constexpr uint8_t LCD_CD    = 21;
constexpr uint8_t LCD_RESET = 22;
```

The data bus is ordered from the least significant bit
to the most significant bit.

```cpp
constexpr uint8_t LCD_DATA_PINS[8] = {
    LCD_D0,
    LCD_D1,
    LCD_D2,
    LCD_D3,
    LCD_D4,
    LCD_D5,
    LCD_D6,
    LCD_D7
};
```

The firmware source files remain the authoritative reference
for the implemented software configuration.

### 13.4 Framebuffer Requirements

The graphical framebuffer requires one bit per pixel.

$$
240 \times 128 = 30,720\ pixels
$$

$$
\frac{30,720}{8} = 3,840\ bytes
$$

| Parameter | Value |
|---|---:|
| Width | 240 pixels |
| Height | 128 pixels |
| Color depth | 1 bit per pixel |
| Full framebuffer size | 3,840 bytes |
| Bytes per graphical row | 30 |

A full ESP32-side framebuffer is feasible for future graphics
development.

The current diagnostic tests can operate directly on the
display controller memory.

### 13.5 Display Memory Layout

The validated 30-column diagnostic configuration uses:

| Memory area | Start | End | Size |
|---|---|---|---:|
| Text memory | 0x0000 | 0x01DF | 480 bytes |
| RAM diagnostic area | 0x0300 | 0x030F | 16 bytes |
| Graphics memory | 0x0400 | 0x12FF | 3,840 bytes |

The diagnostic RAM test area is outside the configured visible
text and graphics memory regions.

The successful RAM test covers the specified diagnostic addresses.

It does not represent a complete memory integrity test.

---

## 14. PlatformIO Configuration

### 14.1 Validated Project Configuration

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

### 14.2 Build Firmware

Execute the following command from the `firmware/Nely_ESP32`
directory.

```bash
~/.platformio/penv/bin/pio run -e esp32devkit
```

### 14.3 Identify Serial Devices

```bash
~/.platformio/penv/bin/pio device list
```

Detected development interface:

```text
/dev/cu.usbserial-0001

USB VID:PID=10C4:EA60
CP2102 USB to UART Bridge Controller
```

The serial device name may differ between development systems.

### 14.4 Upload Firmware

```bash
~/.platformio/penv/bin/pio run \
    -e esp32devkit \
    -t upload \
    --upload-port /dev/cu.usbserial-0001
```

### 14.5 Serial Monitor

```bash
~/.platformio/penv/bin/pio device monitor \
    -p /dev/cu.usbserial-0001 \
    -b 115200
```

### 14.6 Development Environment Observations

The initial installation using Espressif32 platform version 9.0.0
experienced a stalled toolchain download.

The development environment was subsequently configured with
Espressif32 platform version 6.12.0.

An initial firmware upload at 115200 baud failed with the
following error:

```text
A fatal error occurred:
The chip stopped responding.
```

Reducing the firmware upload speed to 57600 baud resulted in
a successful upload with verified flash contents.

The serial monitor continues to operate at 115200 baud.

---

## 15. Diagnostic Firmware

### 15.1 Firmware Version

Current diagnostic firmware revision:

```text
V0.0.7
```

### 15.2 Serial Interface

| Parameter | Value |
|---|---|
| Baud rate | 115200 |
| Data bits | 8 |
| Parity | None |
| Stop bits | 1 |

### 15.3 Available Serial Commands

| Command | Function |
|---|---|
| `help` | Display command overview |
| `idle` | Set bus idle state |
| `reset` | Execute hardware reset |
| `status` | Read LCD controller status |
| `scan` | Perform 20 status reads |
| `read` | Static status read |
| `bus` | Display input levels |
| `monitor` | Continuous status monitoring |
| `stop` | Stop diagnostics |
| `ram` | Execute RAM write/read test |
| `init30` | Initialize 30-column configuration |
| `init40` | Initialize 40-column configuration |
| `text` | Text test using 30 columns |
| `text40` | Text test using 40 columns |
| `fill` | Enable all display pixels |
| `clear` | Clear display pixels |
| `bars` | Render horizontal bars |
| `bars40` | Render bars using 40-byte rows |
| `checker` | Render checkerboard pattern |
| `off` | Disable display output |

The 40-column commands are experimental diagnostic options.

The primary hardware configuration uses 30 columns.

### 15.4 Firmware Development History

| Revision | Development milestone |
|---|---|
| Initial firmware | Serial communication verification |
| V0.0.2 | Standalone GPIO diagnostics |
| V0.0.5 | Write-only text and graphics diagnostics |
| V0.0.7 | Bidirectional communication and display diagnostics |

Intermediate experimental revisions were used during hardware
development.

---

## 16. Hardware Validation

### 16.1 ESP32 Standalone Test

- [x] USB communication verified
- [x] USB serial interface identified
- [x] ESP32 processor identified
- [x] Flash capacity identified
- [x] Development framework installed
- [x] Firmware compiled
- [x] Firmware uploaded
- [x] Serial output verified

Initial serial output:

```text
ESP32 Nely Hardware Test
```

### 16.2 GPIO Output Verification

The ESP32 was initially tested independently of the display.

The GPIO test firmware was used to verify static HIGH and LOW
output levels.

| ESP32 Board | LCD Signal | HIGH | LOW |
|---|---|---:|---:|
| D13 | D0 | 3.26 V | 0 V |
| D14 | D1 | 3.26 V | 0 V |
| D25 | D2 | 3.26 V | 0 V |
| D26 | D3 | 3.26 V | 0 V |
| D27 | D4 | 3.26 V | 0 V |
| D32 | D5 | 3.26 V | 0 V |
| D33 | D6 | 3.26 V | 0 V |
| D23 | D7 | 3.26 V | 0 V |
| D18 | WR_N | 3.26 V | 0 V |
| D19 | CE_N | 3.26 V | 0 V |
| D21 | C_D | 3.26 V | 0 V |
| D22 | RESET/Q1 | 3.26 V | 0 V |

The RD_N control circuit was implemented and measured separately
during the subsequent bidirectional interface development.

### 16.3 Wiring Fault Identification

During the initial physical data bus verification, LCD data
signal D6 remained at approximately 0.59 V.

The connection was accidentally installed on ESP32 D35 instead
of D33.

The wiring was corrected.

Subsequent GPIO tests confirmed the expected signal behavior.

This fault was caused by the physical wiring.

### 16.4 Controller Status Register Verification

Successful status register values included:

```text
0x23 = 00100011
0xA3 = 10100011
```

Both values contain:

- STA0 = 1
- STA1 = 1

The controller reported command and data readiness.

A repeated status scan produced:

```text
Ready    : 20 / 20
All LOW  : 0 / 20
All HIGH : 0 / 20
Other    : 0 / 20
```

Result: **PASS**

### 16.5 Display RAM Write/Read Verification

The diagnostic firmware initialized the display using:

```text
Text home    = 0x0000
Graphic home = 0x0400
Bytes/row    = 30
Status       = 0x2B
```

The following test patterns were written to display memory
and subsequently read back.

| Address | Written | Read | Result |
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

```text
PASS: 16 / 16
FAIL: 0 / 16
Final status: 0x2B

RAM TEST SUCCESSFUL
```

Result: **PASS**

The test confirms successful bidirectional communication across
all eight data bits for the tested patterns and memory addresses.

### 16.6 Initial Display Output Investigation

During early testing, no visible display output was observed
despite successful controller communication.

The following functions had already been verified:

- Hardware reset
- Data bus operation
- Command transmission
- Status register readback
- Display RAM write operations
- Display RAM read operations

The remaining issue was traced to insufficient negative
LCD contrast voltage.

| V0 voltage | Observation |
|---:|---|
| Approximately +3.21 V | No visible output |
| Approximately 0 V | No visible output |
| Approximately −9.7 V | No visible output |
| Approximately −10.38 V | No visible output |
| Approximately −11.1 V | Faint visible output |
| Approximately −12.4 V | Readable display |

The successful contrast configuration was established using
the internal negative voltage output at CN1 pin 20.

### 16.7 Functional Display Verification

| Test | Result |
|---|---|
| Hardware reset | PASS |
| Controller status read | PASS |
| Status scan | PASS |
| RAM write/read | PASS |
| Text mode | PASS |
| Graphics mode | PASS |
| Contrast adjustment | PASS |
| Backlight operation | PASS |

The successful tests demonstrate functional operation of the
investigated display module with the ESP32 prototype.

### 16.8 Outstanding Graphical Verification

- [ ] Verify every individual pixel position
- [ ] Verify the complete display border
- [ ] Perform systematic horizontal line testing
- [ ] Perform systematic vertical line testing
- [ ] Check for missing rows and columns
- [ ] Measure full-screen refresh time
- [ ] Verify repeated framebuffer updates
- [ ] Perform extended graphical stability testing

---

## 17. Troubleshooting Matrix

| Observation | Possible cause | Recommended verification |
|---|---|---|
| ESP32 not detected | USB cable or serial driver | Verify USB data connection |
| Firmware upload stops responding | Serial communication issue | Test 57600 baud upload speed |
| Arduino.h not found by IntelliSense | Incorrect project context or include configuration | Open the PlatformIO project directory and rebuild the index |
| ESP32 fails to boot | GPIO conflict or power issue | Inspect external wiring |
| Data line remains LOW | Incorrect GPIO or wiring fault | Verify the physical board pin |
| D6 remains near 0.59 V | Incorrect connection to D35 | Verify connection to D33 |
| Status register returns 0x00 | Missing supply, inactive controller or bus fault | Verify power and control signals |
| Status register returns 0xFF | Floating or incorrectly driven bus | Verify RD_N, CE_N and GPIO direction |
| RAM readback fails | Data bus or timing issue | Verify all eight data channels |
| RAM passes but display remains blank | Incorrect contrast or display configuration | Measure VEE and V0 |
| Faint graphical output | Insufficient contrast | Compare V0 with the validated operating point |
| Backlight remains off | LED wiring or supply issue | Verify separate backlight wires |
| Random graphical content | Uninitialized memory or communication fault | Verify initialization and memory contents |
| Repeating graphical corruption | Data bus assignment or timing | Verify all eight data lines |
| Missing vertical sections | Segment driver or data transfer issue | Inspect test patterns |
| Missing horizontal sections | Common driver or addressing issue | Verify controller configuration |
| Intermittent operation | Supply instability or poor contacts | Verify wiring and supply stability |
| Failure after ESP32 reset | Startup sequencing issue | Verify reset and enable signals |

The listed causes are diagnostic hypotheses unless explicitly
confirmed by the recorded hardware investigation.

---

## 18. Future Peripheral Integration

### 18.1 Rotary Encoder

A KY-040 rotary encoder is available for future user interface
development.

Planned functions include:

- Menu navigation
- Parameter selection
- Page selection
- Diagnostic menu access
- Backlight brightness adjustment

Electronic contrast adjustment would require additional circuitry.

The current contrast adjustment is mechanical.

### 18.2 Temperature Sensor

The original display assembly includes a temperature-dependent
component connected through two separate wires.

The sensor remains disconnected from the ESP32.

GPIO 34 is provisionally reserved for analog measurement.

Planned functions include:

- Temperature measurement
- Temperature monitoring
- Calibration
- Automatic contrast compensation
- Sensor fault detection

The exact sensor type and electrical characteristics require
further verification.

See [Temperature Sensor](temperature-sensor.md).

### 18.3 LED Backlight Control

The current LED backlight operates at fixed brightness through
an external 10 Ω resistor.

Future firmware-controlled brightness adjustment will require:

- An available PWM-capable GPIO
- An external switching transistor or MOSFET
- Appropriate LED current limitation
- A defined startup state
- Electrical and thermal verification

GPIO 4 is unavailable for this purpose because it controls RD_N.

Direct LED backlight operation through an ESP32 GPIO is excluded.

### 18.4 Graphics Development

Future graphics development may include:

- Full framebuffer support
- Individual pixel addressing
- Horizontal and vertical lines
- Rectangles
- Circles
- Bitmap rendering
- Custom fonts
- Icons
- Graphical menus
- Partial display updates
- Refresh rate optimization

The existing diagnostic firmware provides the foundation
for a dedicated display driver.

### 18.5 Wireless Communication

Potential future communication interfaces include:

- Wi-Fi
- MQTT
- HTTP
- Home Assistant
- Network monitoring services
- Local diagnostic interfaces

Wireless functionality remains outside the scope of the
current diagnostic firmware.

---

## 19. Hardware Component List

### 19.1 Current Prototype

| Reference | Component | Value / Type | Quantity |
|---|---|---|---:|
| U1 | ESP32 development board | DevKit V1, 30-pin | 1 |
| LCD1 | Graphical LCD module | NT-G2401281A-FFSESW-NY | 1 |
| PSU1 | Breadboard power supply | ELEGOO | 1 |
| Q1 | NPN transistor | 2N2222A | 1 |
| PR1 | Adjustable trimmer | 100 kΩ W104 | 1 |
| R1 | Backlight resistor | 10 Ω | 1 |
| R2 | Contrast resistor | 10 kΩ | 1 |
| R3 | Reset base resistor | 1 kΩ | 1 |
| R4 | Reset base pull-down | 100 kΩ | 1 |
| R5 | Read control resistor | 1 kΩ | 1 |
| R6 | Read control pull-up | 10 kΩ | 1 |
| R7, R9, R11, R14, R16, R18, R20, R22 | Data bus series resistors | 5 kΩ | 8 |
| R8, R10, R12, R13, R15, R17, R19, R21 | Data bus pull-down resistors | 10 kΩ | 8 |
| R23–R25 | Control signal resistors | 1 kΩ | 3 |

### 19.2 Resistor Summary

| Resistance | Schematic quantity |
|---|---:|
| 10 Ω | 1 |
| 1 kΩ | 5 |
| 5 kΩ | 8 |
| 10 kΩ | 10 |
| 100 kΩ | 1 |
| **Total fixed resistors** | **25** |
| 100 kΩ adjustable trimmer | 1 |

The schematic quantities represent equivalent electrical values.

Where two parallel 2 kΩ resistors replace a single 1 kΩ resistor,
the physical component count increases accordingly.

### 19.3 Development Equipment

| Equipment | Status |
|---|---|
| BENNING MM 3 multimeter | Available |
| Breadboard | In use |
| Jumper wires | In use |
| USB-C data cable | In use |
| 90 × 70 mm perfboard | Available |
| KY-040 rotary encoder | Available |

---

## 20. Future Hardware Development

### 20.1 Perfboard Prototype

The next hardware development stage is a soldered perfboard
prototype based on the verified breadboard circuit.

| Parameter | Specification |
|---|---|
| Board dimensions | 90 × 70 mm |
| Pad arrangement | Individual isolated pads |
| Grid pitch | 2.54 mm |
| Columns | 31 |
| Rows | 26 |
| Main grid positions | 806 |
| Design software | EasyEDA Pro |
| PCB document | 02-Perfboard-Prototype |
| Development status | Layout planning |

The primary objectives are:

- Reduce temporary wiring
- Eliminate unreliable breadboard contacts
- Improve mechanical stability
- Improve measurement reproducibility
- Simplify continued firmware development
- Establish a reference for future PCB development

### 20.2 Production PCB

A dedicated PCB is planned after successful validation of the
soldered prototype.

The production design should address:

- Bidirectional logic-level compatibility
- Power supply distribution
- Local decoupling
- Power sequencing
- Connector placement
- Mechanical mounting
- Backlight current control
- Contrast adjustment range
- Temperature sensor integration
- Signal integrity
- Test point accessibility

### 20.3 Outstanding Engineering Tasks

- [x] Identify the ESP32 processor revision
- [x] Verify installed flash capacity
- [x] Establish the development environment
- [x] Record Arduino framework version
- [x] Compile diagnostic firmware
- [x] Upload diagnostic firmware
- [x] Verify physical GPIO assignments
- [x] Implement bidirectional communication
- [x] Verify hardware reset
- [x] Verify controller status register
- [x] Verify display RAM communication
- [x] Establish the required contrast voltage
- [x] Render visible text
- [x] Render visible graphics
- [x] Verify backlight operation
- [ ] Complete perfboard layout
- [ ] Assemble soldered prototype
- [ ] Repeat electrical validation
- [ ] Verify independent power sequencing
- [ ] Evaluate active level translation
- [ ] Verify operation across supply tolerances
- [ ] Measure display refresh performance
- [ ] Perform extended stability testing
- [ ] Develop dedicated PCB
- [ ] Qualify final hardware design

---

## 21. References

- [Espressif ESP32 GPIO Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html)
- [Espressif ESP32 Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf)
- [ESP32 Arduino Core](https://github.com/espressif/arduino-esp32)
- [PlatformIO](https://platformio.org/)
- [PlatformIO Espressif32 Platform](https://github.com/platformio/platform-espressif32)
- [Toshiba T6963CFG Datasheet](https://www.ims-refacciones-industriales.com/datasheet/T6963CFG.pdf)
- [Texas Instruments SN74HCT245 Datasheet](https://www.ti.com/lit/ds/symlink/sn74hct245.pdf)
- [U8g2 Graphics Library](https://github.com/olikraus/u8g2)
- [U8g2 Display Constructors](https://github.com/olikraus/u8g2/wiki/u8g2setupcpp)

---

## 22. Related Documentation

### Hardware Analysis

- [Hardware Analysis](hardware-analysis.md)
- [Component Identification](component-identification.md)
- [Connector Pinout](pinout.md)
- [Power Supply Analysis](power-supply.md)
- [Contrast Control](contrast-control.md)
- [Backlight Analysis](backlight.md)
- [Temperature Sensor](temperature-sensor.md)
- [Test Results](test-results.md)

### Hardware Schematics

- [Hardware Test Setup V0.0.2 – PDF](../hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.pdf)
- [Hardware Test Setup V0.0.2 – PNG](../hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.png)

### Firmware

- [PlatformIO Configuration](../firmware/Nely_ESP32/platformio.ini)
- [GPIO Definitions](../firmware/Nely_ESP32/include/pins.h)
- [Diagnostic Firmware](../firmware/Nely_ESP32/src/main.cpp)

---

## 23. Conclusion

The integration of the Nely NT-G2401281A-FFSESW-NY graphical
LCD module with the ESP32 DevKit V1 has been successfully
demonstrated.

The prototype supports bidirectional communication with the
Toshiba T6963CFG controller.

Controller status polling, display RAM write/read operations,
text rendering and graphical output have been successfully verified.

The original display output problem was resolved by identifying
the negative voltage output at CN1 pin 20 and implementing the
external contrast adjustment circuit.

A readable display was obtained at approximately −12.4 V
on the V0 contrast input.

The current breadboard implementation provides a functional
reference for continued firmware and hardware development.

The next development stage is the construction and validation
of a soldered perfboard prototype.

---

**Hardware revision:** V0.0.2<br>
**Firmware revision:** V0.0.7<br>
**Integration status:** Functional breadboard prototype<br>
**Next hardware revision:** Perfboard prototype<br>
**Production qualification:** Pending<br>
**Last updated:** 2026-12-31