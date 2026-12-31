# ESP32 Integration

> **Bench update** — [Firmware 0.0.7 wiring and test results](bench-0.0.7.md) supersede earlier proposals and pending status entries below. CN1.20 supplies VEE. /RD uses D4. The prototype passed 16 RAM comparisons and rendered text and graphics.

## 1. Overview

This document describes the planned integration of the Nely NT-G2401281A-FFSESW-NY graphical LCD module with an ESP32 microcontroller.

The initial implementation uses an 8-bit parallel interface and the U8g2 graphics library.

The development platform is an ESP32 DevKit V1 equipped with a USB-C interface and 30 header pins.

The primary objectives are:

- Establish reliable communication with the Toshiba T6963CFG.
- Protect the ESP32 from incompatible voltage levels.
- Initialize the LCD controller.
- Verify graphical rendering.
- Establish a reliable external power supply configuration.
- Prepare future integration of additional peripherals.
- Provide a reproducible hardware and firmware configuration.

## 2. Integration Status

| Task | Status |
|---|---|
| ESP32 development board selection | Completed |
| Display connector reconstruction | Completed |
| Preliminary GPIO assignment | Completed |
| Graphics library selection | Completed |
| Initial test firmware | Prepared |
| Logic-level conversion design | Proposed |
| Power distribution design | Proposed |
| Firmware compilation | Pending |
| GPIO verification | Pending |
| Physical interface assembly | Pending |
| Controller initialization | Pending |
| First graphical output | Pending |
| Long-term stability testing | Pending |

## 3. Development Platform

### 3.1 Selected Microcontroller

| Parameter | Specification |
|---|---|
| Development board | ESP32 DevKit V1 |
| Header configuration | 30 pins |
| USB connector | USB-C |
| Processor architecture | Xtensa LX6 |
| Maximum CPU frequency | 240 MHz |
| Logic voltage | 3.3 V |
| Wireless connectivity | Wi-Fi and Bluetooth |
| Development framework | Arduino |
| Graphics library | U8g2 |

The exact installed ESP32 module revision and flash capacity remain subject to hardware verification.

### 3.2 Platform Selection

The ESP32 was selected because it provides:

- Sufficient general-purpose input/output pins
- Sufficient memory for full framebuffer operation
- Hardware analog-to-digital converters
- Hardware PWM capabilities
- Integrated wireless communication
- Arduino framework support
- U8g2 graphics library compatibility
- Support for future MQTT integration

### 3.3 Development Environment

| Component | Planned configuration |
|---|---|
| Host computer | Apple MacBook Air |
| Operating system | macOS |
| Source code editor | Visual Studio Code |
| Version control | Git |
| Repository hosting | GitHub |
| Firmware framework | Arduino |
| Graphics library | U8g2 |
| Serial communication | USB-C |
| Serial baud rate | 115200 |

The final toolchain and library versions will be recorded after successful compilation and hardware validation.

## 4. Display Interface Requirements

The Toshiba T6963CFG uses an 8080-style parallel host interface.

The initial implementation uses write-only communication.

### 4.1 Required Signals

| Signal group | Required GPIOs |
|---|---:|
| Eight-bit data bus | 8 |
| Write enable | 1 |
| Chip enable | 1 |
| Command / Data | 1 |
| Hardware reset | 1 |
| Total | 12 |

The read enable signal is permanently held HIGH at the display side.

Font selection is initially configured through a fixed connection to logic ground.

### 4.2 Interface Characteristics

| Parameter | Configuration |
|---|---|
| Interface type | Parallel 8080 |
| Data width | 8 bits |
| Communication direction | ESP32 to LCD |
| Read operations | Disabled |
| Status register polling | Disabled |
| Hardware reset | Enabled |
| Font configuration | 8 × 8 |
| Horizontal resolution | 240 pixels |
| Vertical resolution | 128 pixels |

The write-only configuration requires suitable command and data timing because controller readiness cannot be verified through status register polling.

## 5. GPIO Selection

The GPIO assignment was selected to minimize conflicts with ESP32 startup configuration, serial communication and future peripherals.

### 5.1 GPIO Selection Criteria

The following GPIO categories were excluded from the initial parallel display interface.

- Boot strapping pins
- Pins associated with internal flash memory
- Input-only GPIOs
- Primary serial communication pins

Additional GPIOs are reserved for future peripherals.

### 5.2 Complete Display GPIO Assignment

| CN1 Pin | Signal | ESP32 GPIO | Configuration |
|---:|---|---|---|
| 1 | FG | — | Initially disconnected |
| 2 | GND | GND | Common ground |
| 3 | VCC | — | External regulated 5 V |
| 4 | V0 | — | External contrast circuitry |
| 5 | /WR | GPIO 18 | Digital output |
| 6 | /RD | — | Fixed HIGH on LCD side |
| 7 | /CE | GPIO 19 | Digital output |
| 8 | C/D | GPIO 21 | Digital output |
| 9 | /RESET | GPIO 22 | Digital output |
| 10 | D0 | GPIO 13 | Digital output |
| 11 | D1 | GPIO 14 | Digital output |
| 12 | D2 | GPIO 25 | Digital output |
| 13 | D3 | GPIO 26 | Digital output |
| 14 | D4 | GPIO 27 | Digital output |
| 15 | D5 | GPIO 32 | Digital output |
| 16 | D6 | GPIO 33 | Digital output |
| 17 | D7 | GPIO 23 | Digital output |
| 18 | FS1 | — | GND |
| 19 | — | — | Unused |
| 20 | — | — | Unused |

This table defines the logical signal assignment.

The proposed physical implementation includes level conversion between the ESP32 and LCD module.

### 5.3 GPIO Assignment by Function

| ESP32 GPIO | Display function |
|---:|---|
| 13 | D0 |
| 14 | D1 |
| 18 | /WR |
| 19 | /CE |
| 21 | C/D |
| 22 | /RESET |
| 23 | D7 |
| 25 | D2 |
| 26 | D3 |
| 27 | D4 |
| 32 | D5 |
| 33 | D6 |

### 5.4 Proposed Peripheral Expansion

| Peripheral | Proposed GPIO | Function |
|---|---:|---|
| Temperature sensor | 34 | ADC1 input |
| Rotary encoder CLK | 35 | Digital input |
| Rotary encoder DT | 36 | Digital input |
| Rotary encoder switch | 39 | Digital input |
| Backlight control | 4 | PWM output |

GPIOs 34, 35, 36 and 39 are input-only pins on the original ESP32.

These pins do not provide internal pull-up or pull-down resistors.

External resistors must be provided where required.

The rotary encoder module must operate with ESP32-compatible logic levels.

The expansion GPIO assignments remain provisional.

## 6. Logic-Level Compatibility

### 6.1 Electrical Characteristics

The ESP32 operates at 3.3 V logic levels.

The Toshiba T6963CFG is supplied with 5 V in the investigated display module.

| Parameter | ESP32 | T6963CFG |
|---|---:|---:|
| Nominal logic supply | 3.3 V | 5.0 V |
| Nominal output HIGH | 3.3 V | 5.0 V |
| Display minimum HIGH input | — | 2.8 V at 5 V |
| Display maximum LOW input | — | 0.8 V |
| 5 V input tolerance | No | Applicable to 5 V operation |

The T6963CFG minimum HIGH input voltage is specified as:

$$
V_{IH(min)} = V_{DD} - 2.2V
$$

At a supply voltage of 5 V:

$$
V_{IH(min)} = 5.0V - 2.2V
$$

$$
V_{IH(min)} = 2.8V
$$

### 6.2 Nominal Logic-Level Margin

Using the nominal ESP32 logic voltage:

$$
V_{MARGIN} = 3.3V - 2.8V
$$

$$
V_{MARGIN} = 0.5V
$$

This nominal calculation indicates that direct communication may be possible under suitable operating conditions.

The calculation does not establish a guaranteed worst-case noise margin.

Additional factors include:

- ESP32 output voltage under load
- Display supply tolerance
- Signal rise and fall times
- Wiring length
- Ground potential differences
- Electrical interference
- Internal pull-up resistors
- Independent power sequencing

A buffered interface is proposed for reliable operation.

## 7. Proposed Logic-Level Conversion

### 7.1 Selected Component

Two SN74HCT245 octal bus transceivers are proposed.

| Parameter | Specification |
|---|---|
| Component | SN74HCT245 |
| Supply voltage | 5 V |
| Channels | 8 |
| Minimum HIGH input | 2.0 V |
| Maximum LOW input | 0.8 V |
| Direction control | DIR |
| Output enable | Active LOW |
| Package for breadboard | PDIP-20 |
| Required quantity | 2 |

The HCT input thresholds allow the ESP32 to control the transceivers using 3.3 V logic signals.

The transceivers provide 5 V logic outputs for the LCD controller.

The standard 74HC245 has different input voltage requirements and must not be assumed to provide equivalent behavior.

### 7.2 Functional Architecture

```mermaid
flowchart TD
    ESP["ESP32 3.3 V"]
    DATA["IC1 SN74HCT245"]
    CTRL["IC2 SN74HCT245"]
    LCD["T6963CFG 5 V"]
    PSU["External 5 V"]

    ESP -->|D0–D7| DATA
    ESP -->|Control signals| CTRL
    DATA -->|8-bit data| LCD
    CTRL -->|WR, CE, CD, RESET| LCD
    PSU --> DATA
    PSU --> CTRL
    PSU --> LCD
```

Both transceivers operate in the A-to-B direction.

Port A is connected to the ESP32.

Port B is connected to the LCD module.

### 7.3 General SN74HCT245 Pin Assignment

| Pin | Signal | Function |
|---:|---|---|
| 1 | DIR | Direction selection |
| 2 | A1 | Channel 1 input |
| 3 | A2 | Channel 2 input |
| 4 | A3 | Channel 3 input |
| 5 | A4 | Channel 4 input |
| 6 | A5 | Channel 5 input |
| 7 | A6 | Channel 6 input |
| 8 | A7 | Channel 7 input |
| 9 | A8 | Channel 8 input |
| 10 | GND | Ground |
| 11 | B8 | Channel 8 output |
| 12 | B7 | Channel 7 output |
| 13 | B6 | Channel 6 output |
| 14 | B5 | Channel 5 output |
| 15 | B4 | Channel 4 output |
| 16 | B3 | Channel 3 output |
| 17 | B2 | Channel 2 output |
| 18 | B1 | Channel 1 output |
| 19 | /OE | Output enable |
| 20 | VCC | +5 V supply |

The input and output definitions apply to the proposed A-to-B configuration.

### 7.4 Direction and Output Enable

| DIR | /OE | Operation |
|---|---|---|
| HIGH | LOW | A to B |
| LOW | LOW | B to A |
| HIGH | HIGH | High impedance |
| LOW | HIGH | High impedance |

The planned configuration uses:

- DIR connected to +5 V.
- /OE LOW during active communication.
- /OE HIGH during startup until the interface is ready.

A controlled output enable circuit is recommended to prevent undefined signals during startup.

The initial firmware does not yet implement dedicated output enable control.

## 8. Data Bus Level Converter – IC1

The first SN74HCT245 is dedicated to the eight display data lines.

### 8.1 Data Line Connections

| ESP32 GPIO | IC1 input | IC1 output | CN1 | Signal |
|---:|---|---|---:|---|
| 13 | Pin 2 – A1 | Pin 18 – B1 | 10 | D0 |
| 14 | Pin 3 – A2 | Pin 17 – B2 | 11 | D1 |
| 25 | Pin 4 – A3 | Pin 16 – B3 | 12 | D2 |
| 26 | Pin 5 – A4 | Pin 15 – B4 | 13 | D3 |
| 27 | Pin 6 – A5 | Pin 14 – B5 | 14 | D4 |
| 32 | Pin 7 – A6 | Pin 13 – B6 | 15 | D5 |
| 33 | Pin 8 – A7 | Pin 12 – B7 | 16 | D6 |
| 23 | Pin 9 – A8 | Pin 11 – B8 | 17 | D7 |

### 8.2 Supply and Configuration

| IC1 Pin | Connection |
|---:|---|
| 1 | +5 V |
| 10 | Common ground |
| 19 | Output enable control |
| 20 | +5 V |

A 100 nF ceramic bypass capacitor is recommended between pins 20 and 10, positioned close to the integrated circuit.

## 9. Control Signal Level Converter – IC2

The second SN74HCT245 handles the display control signals.

### 9.1 Control Line Connections

| ESP32 GPIO | IC2 input | IC2 output | CN1 | Signal |
|---:|---|---|---:|---|
| 18 | Pin 2 – A1 | Pin 18 – B1 | 5 | /WR |
| 19 | Pin 3 – A2 | Pin 17 – B2 | 7 | /CE |
| 21 | Pin 4 – A3 | Pin 16 – B3 | 8 | C/D |
| 22 | Pin 5 – A4 | Pin 15 – B4 | 9 | /RESET |

### 9.2 Unused Channels

| IC2 Pin | Signal | Connection |
|---:|---|---|
| 6 | A5 | GND |
| 7 | A6 | GND |
| 8 | A7 | GND |
| 9 | A8 | GND |
| 11 | B8 | Unconnected |
| 12 | B7 | Unconnected |
| 13 | B6 | Unconnected |
| 14 | B5 | Unconnected |

Unused inputs are connected to defined logic levels to prevent floating CMOS inputs.

### 9.3 Supply and Configuration

| IC2 Pin | Connection |
|---:|---|
| 1 | +5 V |
| 10 | Common ground |
| 19 | Output enable control |
| 20 | +5 V |

A separate 100 nF ceramic bypass capacitor is recommended between pins 20 and 10.

## 10. Fixed Display Connections

Several display connections do not require individual ESP32 GPIOs.

| CN1 Pin | Signal | Connection |
|---:|---|---|
| 1 | FG | Initially disconnected |
| 2 | GND | Common ground |
| 3 | VCC | External regulated 5 V |
| 4 | V0 | Experimental contrast circuit |
| 6 | /RD | +5 V |
| 18 | FS1 | GND |
| 19 | — | Disconnected |
| 20 | — | Disconnected |

### 10.1 Read Enable

The /RD input is permanently held HIGH.

This prevents the LCD controller from intentionally driving the data bus during normal write-only operation.

Controller status polling and display memory readback are unavailable in this configuration.

### 10.2 Font Selection

FS0 is permanently connected to logic ground on the display PCB.

FS1 is connected to ground through CN1 pin 18.

This results in the following configuration.

| Parameter | Value |
|---|---|
| FS0 | LOW |
| FS1 | LOW |
| Character width | 8 pixels |
| Character height | 8 pixels |
| Characters per line | 30 |
| Character rows | 16 |

The configuration is compatible with a 30-byte graphical row at the native display resolution.

## 11. Power Supply Architecture

### 11.1 Development Configuration

The development setup uses two separate power sources.

| Device | Power source |
|---|---|
| ESP32 DevKit V1 | MacBook USB-C |
| LCD module | External regulated 5 V |
| Data bus buffer | External regulated 5 V |
| Control signal buffer | External regulated 5 V |
| LED backlight | External 5 V with current limiting |
| Temperature sensor | Future 3.3 V measurement circuit |

```mermaid
flowchart TD
    MAC["MacBook USB-C"]
    ESP["ESP32 DevKit V1"]
    PSU["ELEGOO 5 V supply"]
    LCD["LCD module"]
    BUF["Two SN74HCT245 buffers"]
    RES["100 Ω experimental resistor"]
    LED["LED backlight"]
    GND["Common ground"]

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

### 11.2 Common Ground

The ESP32 and display circuitry require a common reference potential.

The following connections must share a common ground.

- ESP32 GND
- External power supply GND
- Display CN1 pin 2
- IC1 pin 10
- IC2 pin 10
- Backlight supply ground during direct resistor testing

The USB-derived positive supply and the external positive supply must remain separate.

### 11.3 Power Sequencing

Independent power sources require additional consideration.

Potential operating conditions include:

- ESP32 powered while the display is unpowered
- Display powered while the ESP32 is unpowered
- ESP32 reset during active display operation
- USB cable disconnection
- External power supply interruption

The final interface must prevent unintended current paths through powered and unpowered components.

Disabling the SN74HCT245 outputs alone does not guarantee protection against backfeeding through its inputs.

The final sequencing and protection arrangement requires validation before independent power cycling.

## 12. Startup Signal Requirements

The initial control signals must be placed in defined states before enabling display communication.

### 12.1 Intended Idle State

| Signal | State | Function |
|---|---|---|
| /WR | HIGH | Write disabled |
| /RD | HIGH | Read disabled |
| /CE | HIGH | Controller deselected |
| C/D | LOW | Defined idle state |
| /RESET | HIGH | Normal operation after reset |
| D0–D7 | LOW | Defined data bus state |

During startup, the controller must receive a valid active-LOW reset pulse.

The Toshiba datasheet specifies that reset must remain LOW for at least five oscillator clock cycles after power-up.

The final implementation must also account for supply stabilization and oscillator startup time.

### 12.2 Hardware Startup Considerations

The proposed design should include:

- Defined output enable states
- Display-side pull-ups for inactive write and chip enable signals
- A defined reset condition
- Defined buffer input levels during ESP32 startup
- Local supply decoupling
- Prevention of unintended bus activity

The final resistor values and enable control implementation remain to be established.

## 13. Firmware Architecture

### 13.1 Graphics Library

The initial implementation uses the U8g2 graphics library.

The library provides support for the Toshiba T6963 controller family and the 240 × 128 display format.

The selected constructor is:

```cpp
U8G2_T6963_240X128_F_8080
```

### 13.2 GPIO Configuration

The initial firmware uses the following GPIO definitions.

```cpp
constexpr uint8_t busPins[] = {
    13, 14, 25, 26,
    27, 32, 33, 23,
    18, 19, 21, 22
};

constexpr uint8_t cnPins[] = {
    10, 11, 12, 13,
    14, 15, 16, 17,
    5, 7, 8, 9
};
```

The order of the GPIO definitions corresponds to:

```cpp
D0, D1, D2, D3,
D4, D5, D6, D7,
WR, CE, CD, RESET
```

### 13.3 Display Constructor

```cpp
#include <Arduino.h>
#include <U8g2lib.h>

U8G2_T6963_240X128_F_8080 lcd(
    U8G2_R0,
    13, 14, 25, 26,
    27, 32, 33, 23,
    18, 19, 21, 22
);
```

The constructor uses the hardware reset signal and the eight parallel data lines.

The GPIO assignment is identical to the planned wiring configuration.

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
| Framebuffer size | 3,840 bytes |
| Bytes per graphical row | 30 |

The required framebuffer size is well within the available internal memory of the selected ESP32 platform.

The full framebuffer implementation was selected to simplify graphics rendering and future interface development.

## 14. Initial Test Firmware

The initial test firmware is intended to be stored at:

`firmware/Nely_ESP32/Nely_ESP32.ino`

### 14.1 Firmware Features

- Serial diagnostic interface
- Sequential GPIO output test
- Hardware reset
- LCD initialization
- Full framebuffer rendering
- Graphical border
- Text rendering
- Animated position indicator
- Checkerboard pattern
- Runtime counter
- Manual display reinitialization

### 14.2 Serial Interface

| Parameter | Value |
|---|---|
| Baud rate | 115200 |
| Data bits | 8 |
| Parity | None |
| Stop bits | 1 |

### 14.3 Serial Commands

| Command | Function |
|---|---|
| `p` | Sequential GPIO output test |
| `t` | Initialize display and start graphical test |
| `r` | Reinitialize an active display test |

The GPIO test is disabled by the firmware after the graphical test has been started.

> [!WARNING]
> The `p` command must only be executed with the display and level converters disconnected from the ESP32.

### 14.4 Communication Limitations

The firmware operates in write-only mode.

Successful transmission of graphical data cannot be interpreted as confirmation that the LCD controller received or processed the commands.

Serial output confirms firmware execution and attempted data transfers.

Physical rendering must be verified independently.

## 15. Hardware Validation Procedure

### Phase 1 – ESP32 Standalone Test

The ESP32 is initially connected exclusively through USB-C.

No external display circuitry is connected.

- [ ] Verify USB communication.
- [ ] Identify the USB serial interface.
- [ ] Verify ESP32 board detection.
- [ ] Install the required development framework.
- [ ] Install U8g2.
- [ ] Compile the initial firmware.
- [ ] Upload the firmware.
- [ ] Verify serial output at 115200 baud.

### Phase 2 – GPIO Verification

Execute the `p` command with the ESP32 operating independently.

Each GPIO will be driven HIGH individually for approximately four seconds.

Measure the voltage relative to ESP32 ground.

| Test | GPIO | Intended signal | Measured HIGH | Measured LOW |
|---:|---:|---|---|---|
| 1 | 13 | D0 | Pending | Pending |
| 2 | 14 | D1 | Pending | Pending |
| 3 | 25 | D2 | Pending | Pending |
| 4 | 26 | D3 | Pending | Pending |
| 5 | 27 | D4 | Pending | Pending |
| 6 | 32 | D5 | Pending | Pending |
| 7 | 33 | D6 | Pending | Pending |
| 8 | 23 | D7 | Pending | Pending |
| 9 | 18 | /WR | Pending | Pending |
| 10 | 19 | /CE | Pending | Pending |
| 11 | 21 | C/D | Pending | Pending |
| 12 | 22 | /RESET | Pending | Pending |

The expected unloaded GPIO voltage is approximately 3.3 V in the HIGH state and approximately 0 V in the LOW state.

### Phase 3 – Level Converter Verification

Test the level converters independently before connecting the LCD module.

- [ ] Verify the 5 V supply.
- [ ] Verify DIR configuration.
- [ ] Verify output enable control.
- [ ] Verify unused input termination.
- [ ] Verify each data channel.
- [ ] Verify each control channel.
- [ ] Verify input and output voltage levels.
- [ ] Verify startup behavior.
- [ ] Verify the absence of 5 V feedback towards the ESP32.

### Phase 4 – Display Connection

- [ ] Disconnect all power supplies.
- [ ] Remove temporary control signal connections.
- [ ] Verify the connector orientation.
- [ ] Connect common ground.
- [ ] Connect the regulated display supply.
- [ ] Connect the buffered data bus.
- [ ] Connect the buffered control signals.
- [ ] Verify the fixed /RD connection.
- [ ] Verify the FS1 configuration.
- [ ] Verify the contrast circuitry.
- [ ] Verify LED current limitation.
- [ ] Check for unintended short circuits.
- [ ] Verify the power sequencing arrangement.

### Phase 5 – Initial Controller Communication

- [ ] Apply power using the validated startup sequence.
- [ ] Verify supply voltages.
- [ ] Verify controller reset.
- [ ] Start the graphical test.
- [ ] Check for visible pixel activity.
- [ ] Verify display orientation.
- [ ] Verify contrast response.
- [ ] Record all observations.

### Phase 6 – Graphical Verification

- [ ] Render a complete border.
- [ ] Render static text.
- [ ] Render horizontal lines.
- [ ] Render vertical lines.
- [ ] Render a checkerboard pattern.
- [ ] Verify individual pixel addressing.
- [ ] Verify the complete 240 × 128 pixel area.
- [ ] Verify repeated framebuffer updates.
- [ ] Check for missing rows or columns.
- [ ] Check for graphical corruption.

## 16. Troubleshooting Matrix

| Observation | Possible cause | Recommended verification |
|---|---|---|
| ESP32 not detected | USB cable or serial driver | Verify USB data connection |
| ESP32 fails to boot | GPIO conflict or power issue | Disconnect external hardware |
| Backlight remains off | LED wiring or supply issue | Verify LED supply separately |
| Uniform white display | Missing initialization or insufficient bias | Verify reset, communication and contrast |
| Uniform dark display | Incorrect bias or display configuration | Verify LCD bias voltages |
| Random graphical content | Uninitialized memory or communication fault | Verify initialization sequence |
| Repeating graphical corruption | Data bus assignment or timing | Verify all eight data lines |
| Missing vertical sections | Segment driver or data transfer issue | Inspect test patterns |
| Missing horizontal sections | Common driver or addressing issue | Verify controller configuration |
| Intermittent display operation | Supply instability or signal integrity | Verify wiring and voltage stability |
| Failure after ESP32 reset | Startup sequencing issue | Verify reset and enable signals |
| Serial output without visible graphics | Write-only communication limitation | Verify physical bus activity |

The listed causes are diagnostic hypotheses.

Each suspected fault requires independent verification.

## 17. Future Peripheral Integration

### 17.1 Rotary Encoder

A KY-040 rotary encoder is available for future user interface development.

Planned functions include:

- Menu navigation
- Parameter selection
- Manual contrast adjustment
- Backlight brightness adjustment
- Page selection
- Diagnostic menu access

### 17.2 Temperature Sensor

The recovered temperature-dependent component may be connected through an external voltage divider.

GPIO 34 is reserved for its analog measurement.

Planned functions include:

- Temperature measurement
- Temperature monitoring
- Calibration
- Automatic contrast compensation
- Sensor fault detection

### 17.3 LED Backlight Control

GPIO 4 is provisionally reserved for PWM brightness control.

The LED assembly will require an external switching stage and appropriate current limitation.

Direct LED operation through an ESP32 GPIO is excluded.

### 17.4 Wireless Communication

Potential future communication interfaces include:

- Wi-Fi
- MQTT
- HTTP
- Home Assistant
- Network monitoring services
- Local diagnostic interfaces

Wireless communication will be implemented after the basic display functionality has been verified.

## 18. Required Hardware

| Component | Quantity | Status |
|---|---:|---|
| ESP32 DevKit V1 | 1 | Available |
| Nely NT-G2401281A LCD | 1 | Available |
| ELEGOO power supply module | 1 | Available |
| BENNING MM 3 | 1 | Available |
| Breadboard | 1 | Available |
| Jumper wires | Various | Available |
| 100 Ω resistor | 1 | Available |
| 100 kΩ resistor | 1 | Available |
| 1 MΩ resistor | 1 | Available |
| 10 kΩ potentiometer | 1 | Available |
| KY-040 rotary encoder | 1 | Available |
| SN74HCT245N | 2 | Availability pending |
| 100 nF ceramic capacitor | 2 | Availability pending |
| Pull-up / pull-down resistors | Various | Design pending |
| Logic-level MOSFET | 1 | Future expansion |

## 19. Outstanding Engineering Tasks

- [ ] Verify the exact ESP32 module revision.
- [ ] Verify the available development environment.
- [ ] Record Arduino framework version.
- [ ] Record U8g2 library version.
- [ ] Confirm firmware compilation.
- [ ] Verify physical GPIO assignments.
- [ ] Finalize the level conversion circuitry.
- [ ] Finalize output enable control.
- [ ] Establish safe power sequencing.
- [ ] Verify the controller initialization timing.
- [ ] Establish the required LCD contrast voltage.
- [ ] Render the first test image.
- [ ] Investigate display refresh performance.
- [ ] Perform extended stability testing.

## 20. References

- [Espressif ESP32 GPIO Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html)
- [Espressif ESP32 Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf)
- [ESP32 Arduino Core](https://github.com/espressif/arduino-esp32)
- [U8g2 Graphics Library](https://github.com/olikraus/u8g2)
- [U8g2 Display Constructors](https://github.com/olikraus/u8g2/wiki/u8g2setupcpp)
- [Toshiba T6963CFG Datasheet](https://www.ims-refacciones-industriales.com/datasheet/T6963CFG.pdf)
- [Texas Instruments SN74HCT245 Datasheet](https://www.ti.com/lit/ds/symlink/sn74hct245.pdf)

## 21. Related Documentation

- [Hardware Analysis](hardware-analysis.md)
- [Component Identification](component-identification.md)
- [Connector Pinout](pinout.md)
- [Power Supply Analysis](power-supply.md)
- [Contrast Control](contrast-control.md)
- [Backlight Analysis](backlight.md)
- [Temperature Sensor](temperature-sensor.md)
- [Test Results](test-results.md)

---

Integration status: Hardware architecture and preliminary GPIO assignment defined.

Physical implementation, firmware compilation and functional display verification remain pending.