#pragma once

#include <Arduino.h>

/*
 * Project: ESP32 Nely 240x128 T6963C
 * Firmware: V0.0.7
 * Hardware revision: V0.0.2
 * Hardware: ESP32 DevKit V1 (30-pin)
 * Display: NT-G2401281A-FFSESW-NY
 * Controller: Toshiba T6963CFG
 * Interface: 8-bit bidirectional parallel
 *
 * Functional breadboard prototype.
 * Electrical qualification pending.
 */

namespace Pins
{
    // --------------------------------------------------
    // LCD 8-bit parallel data bus
    // --------------------------------------------------

    constexpr uint8_t LCD_D0 = 13;  // CN1 Pin 10
    constexpr uint8_t LCD_D1 = 14;  // CN1 Pin 11
    constexpr uint8_t LCD_D2 = 25;  // CN1 Pin 12
    constexpr uint8_t LCD_D3 = 26;  // CN1 Pin 13
    constexpr uint8_t LCD_D4 = 27;  // CN1 Pin 14
    constexpr uint8_t LCD_D5 = 32;  // CN1 Pin 15
    constexpr uint8_t LCD_D6 = 33;  // CN1 Pin 16
    constexpr uint8_t LCD_D7 = 23;  // CN1 Pin 17

    // --------------------------------------------------
    // LCD control signals
    // --------------------------------------------------

    constexpr uint8_t LCD_WR    = 18;  // CN1 Pin 5
    constexpr uint8_t LCD_RD    = 4;   // CN1 Pin 6
    constexpr uint8_t LCD_CE    = 19;  // CN1 Pin 7
    constexpr uint8_t LCD_CD    = 21;  // CN1 Pin 8
    constexpr uint8_t LCD_RESET = 22;  // CN1 Pin 9 via Q1

    // --------------------------------------------------
    // Data bus ordered from LSB to MSB
    // --------------------------------------------------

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

    // --------------------------------------------------
    // Inverted RESET through external 2N2222A
    // --------------------------------------------------

    constexpr uint8_t RESET_ACTIVE   = HIGH;
    constexpr uint8_t RESET_INACTIVE = LOW;

    // --------------------------------------------------
    // Active-low control signals
    // --------------------------------------------------

    constexpr uint8_t WR_ACTIVE   = LOW;
    constexpr uint8_t WR_INACTIVE = HIGH;

    constexpr uint8_t RD_ACTIVE   = LOW;
    constexpr uint8_t RD_INACTIVE = HIGH;

    constexpr uint8_t CE_ACTIVE   = LOW;
    constexpr uint8_t CE_INACTIVE = HIGH;

    // --------------------------------------------------
    // Command / Data selection
    // --------------------------------------------------

    constexpr uint8_t LCD_COMMAND = HIGH;
    constexpr uint8_t LCD_DATA    = LOW;

    /*
     * Hardware connections
     *
     * Hardware revision V0.0.2
     *
     * CN1 Pin 1  - FG frame ground (unconnected)
     * CN1 Pin 2  - Common GND
     * CN1 Pin 3  - External +5V supply
     * CN1 Pin 4  - V0 contrast input
     * CN1 Pin 5  - WR_N
     * CN1 Pin 6  - RD_N
     * CN1 Pin 7  - CE_N
     * CN1 Pin 8  - C/D
     * CN1 Pin 9  - RESET_N
     * CN1 Pin 10 - D0
     * CN1 Pin 11 - D1
     * CN1 Pin 12 - D2
     * CN1 Pin 13 - D3
     * CN1 Pin 14 - D4
     * CN1 Pin 15 - D5
     * CN1 Pin 16 - D6
     * CN1 Pin 17 - D7
     * CN1 Pin 18 - FS1 connected to GND
     * CN1 Pin 19 - BL_IN (unconnected)
     * CN1 Pin 20 - VEE negative voltage output
     *
     * Bidirectional data bus D0-D7
     *
     * 8 x 5 kOhm series resistors
     * 8 x 10 kOhm pull-down resistors
     * Pull-downs located on the ESP32 side
     *
     * Measured sample series resistance: 5.07 kOhm
     * Measured HIGH during status read: approx. 3.04 V
     *
     * Control signals
     *
     * WR_N - R23 - 1 kOhm series resistor
     * CE_N - R24 - 1 kOhm series resistor
     * C/D  - R25 - 1 kOhm series resistor
     *
     * RD_N
     *
     * R5 - 1 kOhm series resistor
     * R6 - 10 kOhm pull-up to ESP32 3V3
     * Pull-up located on the LCD side of R5
     *
     * Hardware reset
     *
     * Q1 - 2N2222A NPN transistor
     * R3 - 1 kOhm base resistor
     * R4 - 100 kOhm base pull-down
     *
     * ESP32 HIGH = LCD reset active
     * ESP32 LOW  = LCD reset inactive
     *
     * Contrast control
     *
     * PR1 - 100 kOhm trimmer (W104)
     * R2  - 10 kOhm fixed resistor
     *
     * PR1 upper terminal connected to GND
     * PR1 lower terminal connected to VEE through R2
     * PR1 wiper connected to CN1 Pin 4
     *
     * VEE: approx. -14.2 V
     * V0:  approx. -12.4 V at readable setting
     *
     * LED backlight
     *
     * R1 - 10 Ohm external series resistor
     * LED_A - Red factory-installed wire via R1 to +5V
     * LED_K - Black factory-installed wire to GND
     *
     * Continuous operating current unqualified.
     *
     * Font selection
     *
     * FS0 - Internally connected to GND
     * FS1 - Externally connected to GND
     *
     * Character size: 8 x 8 pixels
     * Text area: 30 columns x 16 rows
     * Graphics area: 30 bytes x 128 rows
     *
     * Power supply
     *
     * ESP32 powered via USB-C
     * LCD powered via external +5V supply
     * Common ground required
     * External 3.3V supply rail unused
     *
     * Temperature sensor
     *
     * Separate factory-installed cable pair
     * Currently disconnected
     * Future ADC integration planned
     *
     * WARNING
     *
     * Never connect VEE or V0 directly to ESP32 GPIOs.
     * Passive data interface requires further qualification.
     */
}