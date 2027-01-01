#include <Arduino.h>
#include "pins.h"
#include <cstring>
#include "soc/gpio_struct.h"

/*
 * Project: ESP32 Nely 240x128 T6963C
 * Firmware: V0.0.7
 *
 * Bidirectional communication
 *
 * - Hardware reset
 * - Status polling
 * - Bus direction switching
 * - RAM write and read verification
 * - Text mode
 * - Graphics mode
 * - Horizontal test bars
 * - Checkerboard pattern
 * - Full screen fill
 * - Communication timeout
 */

namespace
{

using namespace Pins;

constexpr const char* VERSION = "0.0.7";

// --------------------------------------------------
// Display configuration
// --------------------------------------------------

constexpr uint16_t LCD_WIDTH  = 240;
constexpr uint16_t LCD_HEIGHT = 128;

constexpr uint16_t TEXT_HOME = 0x0000;
constexpr uint16_t RAM_TEST  = 0x0300;
constexpr uint16_t GRAPH_HOME = 0x0400;

constexpr uint16_t TEXT_ROWS = 16;

constexpr unsigned long TIMEOUT_MS = 100;

uint16_t columns = 30;

bool busIsOutput = false;
bool monitorActive = false;
bool staticReadActive = false;

unsigned long lastMonitor = 0;

// --------------------------------------------------
// T6963C commands
// --------------------------------------------------

constexpr uint8_t CMD_ADDRESS     = 0x24;

constexpr uint8_t CMD_TEXT_HOME   = 0x40;
constexpr uint8_t CMD_TEXT_AREA   = 0x41;
constexpr uint8_t CMD_GRAPH_HOME  = 0x42;
constexpr uint8_t CMD_GRAPH_AREA  = 0x43;

constexpr uint8_t CMD_OR_MODE     = 0x80;

constexpr uint8_t CMD_DISPLAY_OFF = 0x90;
constexpr uint8_t CMD_TEXT_ON     = 0x94;
constexpr uint8_t CMD_GRAPH_ON    = 0x98;
constexpr uint8_t CMD_BOTH_ON     = 0x9C;

constexpr uint8_t CMD_WRITE_INC   = 0xC0;
constexpr uint8_t CMD_READ_INC    = 0xC1;

// --------------------------------------------------
// Data bus input
// --------------------------------------------------

void busInput()
{
    for (auto pin : LCD_DATA_PINS)
    {
        pinMode(pin, INPUT);
    }

    busIsOutput = false;
}

// --------------------------------------------------
// Data bus output
// --------------------------------------------------

void busOutput(uint8_t value)
{
    if (!busIsOutput)
    {
        for (auto pin : LCD_DATA_PINS)
        {
            pinMode(pin, OUTPUT);
        }

        busIsOutput = true;
    }

    for (int i = 0; i < 8; ++i)
    {
        digitalWrite(
            LCD_DATA_PINS[i],
            (value >> i) & 1
        );
    }

    delayMicroseconds(10);
}

// --------------------------------------------------
// Read data bus
// --------------------------------------------------

uint8_t busRead()
{
    const uint32_t lowPins = GPIO.in;
    const uint32_t highPins = GPIO.in1.val;

    uint8_t value = 0;

    for (int i = 0; i < 8; ++i)
    {
        const uint8_t pin = LCD_DATA_PINS[i];

        bool state;

        if (pin < 32)
        {
            state = (lowPins >> pin) & 1U;
        }
        else
        {
            state = (highPins >> (pin - 32)) & 1U;
        }

        if (state)
        {
            value |= (1U << i);
        }
    }

    return value;
}

// --------------------------------------------------
// Disable all transfers
// --------------------------------------------------

void disableTransfers()
{
    digitalWrite(LCD_CE, CE_INACTIVE);
    digitalWrite(LCD_RD, RD_INACTIVE);
    digitalWrite(LCD_WR, WR_INACTIVE);

    delayMicroseconds(10);
}

// --------------------------------------------------
// Idle
// --------------------------------------------------

void idle()
{
    disableTransfers();

    busInput();

    digitalWrite(
        LCD_CD,
        LCD_COMMAND
    );

    monitorActive = false;
    staticReadActive = false;
}

// --------------------------------------------------
// Hardware reset
// --------------------------------------------------

void resetLCD()
{
    idle();

    digitalWrite(
        LCD_RESET,
        RESET_ACTIVE
    );

    delay(150);

    digitalWrite(
        LCD_RESET,
        RESET_INACTIVE
    );

    delay(300);

    Serial.println("LCD reset OK");
}

// --------------------------------------------------
// Start read transaction
// --------------------------------------------------

void beginRead(uint8_t mode)
{
    disableTransfers();

    if (busIsOutput)
    {
        busInput();
    }

    digitalWrite(LCD_CD, mode);

    delayMicroseconds(10);

    digitalWrite(LCD_CE, CE_ACTIVE);

    delayMicroseconds(10);

    digitalWrite(LCD_RD, RD_ACTIVE);

    delayMicroseconds(30);
}

// --------------------------------------------------
// End read transaction
// --------------------------------------------------

void endRead()
{
    digitalWrite(LCD_RD, RD_INACTIVE);

    delayMicroseconds(10);

    digitalWrite(LCD_CE, CE_INACTIVE);

    delayMicroseconds(10);
}

// --------------------------------------------------
// Read controller status
// --------------------------------------------------

uint8_t readStatus()
{
    beginRead(LCD_COMMAND);

    const uint8_t value = busRead();

    endRead();

    return value;
}

// --------------------------------------------------
// Wait for STA0 + STA1
// --------------------------------------------------

bool waitReady()
{
    const unsigned long start = millis();

    uint8_t status = 0;

    do
    {
        status = readStatus();

        if (
            status != 0xFF &&
            (status & 0x03) == 0x03
        )
        {
            return true;
        }

        delayMicroseconds(20);

    } while (millis() - start < TIMEOUT_MS);

    Serial.printf(
        "ERROR: LCD timeout, status=0x%02X\n",
        status
    );

    idle();

    return false;
}

// --------------------------------------------------
// Write data or command
// --------------------------------------------------

bool writeByte(uint8_t value, uint8_t mode)
{
    if (!waitReady())
    {
        return false;
    }

    disableTransfers();

    digitalWrite(LCD_CD, mode);

    busOutput(value);

    delayMicroseconds(10);

    digitalWrite(LCD_CE, CE_ACTIVE);

    delayMicroseconds(10);

    digitalWrite(LCD_WR, WR_ACTIVE);

    delayMicroseconds(20);

    digitalWrite(LCD_WR, WR_INACTIVE);

    delayMicroseconds(10);

    digitalWrite(LCD_CE, CE_INACTIVE);

    delayMicroseconds(10);

    // Release data bus before next read

    busInput();

    delayMicroseconds(10);

    return true;
}

// --------------------------------------------------
// Command
// --------------------------------------------------

bool cmd(uint8_t value)
{
    return writeByte(
        value,
        LCD_COMMAND
    );
}

// --------------------------------------------------
// Parameter / data
// --------------------------------------------------

bool param(uint8_t value)
{
    return writeByte(
        value,
        LCD_DATA
    );
}

// --------------------------------------------------
// Register write
// --------------------------------------------------

bool reg16(uint8_t command, uint16_t value)
{
    return
        param(value & 0xFF) &&
        param((value >> 8) & 0xFF) &&
        cmd(command);
}

// --------------------------------------------------
// Set RAM address
// --------------------------------------------------

bool setAddress(uint16_t address)
{
    return reg16(
        CMD_ADDRESS,
        address
    );
}

// --------------------------------------------------
// Write RAM and increment address
// --------------------------------------------------

bool writeRAM(uint8_t value)
{
    return
        param(value) &&
        cmd(CMD_WRITE_INC);
}

// --------------------------------------------------
// Read RAM and increment address
// --------------------------------------------------

bool readRAM(uint8_t& value)
{
    if (!cmd(CMD_READ_INC))
    {
        return false;
    }

    if (!waitReady())
    {
        return false;
    }

    beginRead(LCD_DATA);

    value = busRead();

    endRead();

    return true;
}

// --------------------------------------------------
// Display initialization
// --------------------------------------------------

bool initLCD(uint16_t cols)
{
    Serial.println();
    Serial.println("=== LCD INITIALIZATION ===");

    columns = cols;

    resetLCD();

    if (!waitReady())
    {
        return false;
    }

    if (!cmd(CMD_DISPLAY_OFF))
    {
        return false;
    }

    if (!cmd(CMD_OR_MODE))
    {
        return false;
    }

    if (!reg16(CMD_TEXT_HOME, TEXT_HOME))
    {
        return false;
    }

    if (!reg16(CMD_TEXT_AREA, columns))
    {
        return false;
    }

    if (!reg16(CMD_GRAPH_HOME, GRAPH_HOME))
    {
        return false;
    }

    if (!reg16(CMD_GRAPH_AREA, columns))
    {
        return false;
    }

    if (!setAddress(0x0000))
    {
        return false;
    }

    if (!waitReady())
    {
        return false;
    }

    Serial.printf(
        "Text home    = 0x%04X\n",
        TEXT_HOME
    );

    Serial.printf(
        "Graphic home = 0x%04X\n",
        GRAPH_HOME
    );

    Serial.printf(
        "Bytes/row    = %u\n",
        columns
    );

    Serial.printf(
        "Status       = 0x%02X\n",
        readStatus()
    );

    Serial.println("Initialization sequence sent.");

    return true;
}

// --------------------------------------------------
// Binary output
// --------------------------------------------------

void printBinary(uint8_t value)
{
    for (int i = 7; i >= 0; --i)
    {
        Serial.print(
            (value >> i) & 1
        );
    }
}

// --------------------------------------------------
// Decode status
// --------------------------------------------------

void printStatus(uint8_t value)
{
    Serial.println();
    Serial.println("===== T6963C STATUS =====");

    Serial.printf(
        "HEX = 0x%02X\n",
        value
    );

    Serial.print("BIN = ");

    printBinary(value);

    Serial.println();
    Serial.println();

    Serial.printf(
        "STA0 Command ready    = %d\n",
        (value >> 0) & 1
    );

    Serial.printf(
        "STA1 Data ready       = %d\n",
        (value >> 1) & 1
    );

    Serial.printf(
        "STA2 Auto read        = %d\n",
        (value >> 2) & 1
    );

    Serial.printf(
        "STA3 Auto write       = %d\n",
        (value >> 3) & 1
    );

    Serial.printf(
        "STA4 Reserved         = %d\n",
        (value >> 4) & 1
    );

    Serial.printf(
        "STA5 Controller ready = %d\n",
        (value >> 5) & 1
    );

    Serial.printf(
        "STA6 Error flag       = %d\n",
        (value >> 6) & 1
    );

    Serial.printf(
        "STA7 Blink status     = %d\n",
        (value >> 7) & 1
    );

    Serial.println("=========================");
}

// --------------------------------------------------
// RAM test — 16 independent test bytes
// --------------------------------------------------

bool ramTest()
{
    const uint8_t pattern[] = {
        0x00,
        0xFF,
        0xAA,
        0x55,
        0x01,
        0x02,
        0x04,
        0x08,
        0x10,
        0x20,
        0x40,
        0x80,
        0x0F,
        0xF0,
        0x33,
        0xCC
    };

    constexpr size_t count = sizeof(pattern);

    unsigned int passed = 0;
    unsigned int failed = 0;

    Serial.println();
    Serial.println("================================");
    Serial.println(" T6963C RAM WRITE / READ TEST");
    Serial.println("================================");

    if (!initLCD(30))
    {
        return false;
    }

    Serial.println("Writing test pattern...");

    if (!setAddress(RAM_TEST))
    {
        return false;
    }

    for (size_t i = 0; i < count; ++i)
    {
        if (!writeRAM(pattern[i]))
        {
            Serial.println("RAM WRITE ERROR");

            return false;
        }
    }

    delay(10);

    Serial.println("Reading test pattern...");
    Serial.println();

    if (!setAddress(RAM_TEST))
    {
        return false;
    }

    for (size_t i = 0; i < count; ++i)
    {
        uint8_t received = 0;

        if (!readRAM(received))
        {
            Serial.println("RAM READ ERROR");

            return false;
        }

        const bool ok =
            received == pattern[i];

        Serial.printf(
            "0x%04X | W: 0x%02X | R: 0x%02X | %s\n",
            static_cast<unsigned int>(RAM_TEST + i),
            pattern[i],
            received,
            ok ? "PASS" : "FAIL"
        );

        if (ok)
        {
            ++passed;
        }
        else
        {
            ++failed;
        }
    }

    Serial.println();
    Serial.println("================================");

    Serial.printf(
        "PASS: %u / %u\n",
        passed,
        static_cast<unsigned int>(count)
    );

    Serial.printf(
        "FAIL: %u / %u\n",
        failed,
        static_cast<unsigned int>(count)
    );

    Serial.printf(
        "Final status: 0x%02X\n",
        readStatus()
    );

    if (failed == 0)
    {
        Serial.println("RAM TEST SUCCESSFUL");
    }
    else
    {
        Serial.println("RAM TEST FAILED");
    }

    Serial.println("================================");
    Serial.println();

    return failed == 0;
}

// --------------------------------------------------
// Text RAM clear
// --------------------------------------------------

bool clearText()
{
    if (!setAddress(TEXT_HOME))
    {
        return false;
    }

    for (uint16_t y = 0; y < TEXT_ROWS; ++y)
    {
        for (uint16_t x = 0; x < columns; ++x)
        {
            if (!writeRAM(0x00))
            {
                return false;
            }
        }

        delay(1);
    }

    return true;
}

// --------------------------------------------------
// Print text
// --------------------------------------------------

bool printText(
    uint16_t x,
    uint16_t y,
    const char* message
)
{
    if (x >= columns || y >= TEXT_ROWS)
    {
        return false;
    }

    const uint16_t address =
        TEXT_HOME + y * columns + x;

    if (!setAddress(address))
    {
        return false;
    }

    while (*message && x < columns)
    {
        const uint8_t character =
            static_cast<uint8_t>(*message++);

        const uint8_t code =
            (character >= 0x20 && character <= 0x7E)
                ? character - 0x20
                : 0x00;

        if (!writeRAM(code))
        {
            return false;
        }

        ++x;
    }

    return true;
}

// --------------------------------------------------
// Text display test
// --------------------------------------------------

bool textTest(uint16_t cols)
{
    if (!initLCD(cols))
    {
        return false;
    }

    Serial.println("Clearing text RAM...");

    if (!clearText())
    {
        return false;
    }

    if (!printText(2, 1, "NELY TECH"))
    {
        return false;
    }

    if (!printText(2, 3, "ESP32 DEVKIT V1"))
    {
        return false;
    }

    if (!printText(2, 5, "TOSHIBA T6963C"))
    {
        return false;
    }

    if (!printText(2, 7, "240 X 128 PIXEL"))
    {
        return false;
    }

    if (!printText(2, 9, "FIRMWARE V0.0.7"))
    {
        return false;
    }

    if (!printText(2, 11, "ABLEMONSTER"))
    {
        return false;
    }

    if (!printText(2, 13, "0123456789 ABCDEF"))
    {
        return false;
    }

    if (!cmd(CMD_TEXT_ON))
    {
        return false;
    }

    Serial.println("Text display enabled.");

    return waitReady();
}

// --------------------------------------------------
// Graphics patterns
// --------------------------------------------------

enum class Pattern : uint8_t
{
    CLEAR,
    FILL,
    BARS,
    CHECKER
};

// --------------------------------------------------
// Graphics display test
// --------------------------------------------------

bool graphicsTest(
    uint16_t cols,
    Pattern pattern
)
{
    if (!initLCD(cols))
    {
        return false;
    }

    if (!setAddress(GRAPH_HOME))
    {
        return false;
    }

    Serial.println();
    Serial.println("Writing graphics RAM...");

    Serial.printf(
        "Total bytes: %u\n",
        columns * LCD_HEIGHT
    );

    for (uint16_t y = 0; y < LCD_HEIGHT; ++y)
    {
        for (uint16_t x = 0; x < columns; ++x)
        {
            uint8_t value = 0;

            switch (pattern)
            {
                case Pattern::CLEAR:

                    value = 0x00;
                    break;

                case Pattern::FILL:

                    value = 0xFF;
                    break;

                case Pattern::BARS:

                    value =
                        ((y / 16) & 1)
                            ? 0xFF
                            : 0x00;

                    break;

                case Pattern::CHECKER:

                    value =
                        ((x + (y / 8)) & 1)
                            ? 0xFF
                            : 0x00;

                    break;
            }

            if (!writeRAM(value))
            {
                Serial.printf(
                    "Graphics error at X=%u Y=%u\n",
                    x,
                    y
                );

                return false;
            }
        }

        if ((y + 1) % 16 == 0)
        {
            Serial.printf(
                "Rows: %u / 128\n",
                y + 1
            );
        }

        delay(1);
    }

    if (!cmd(CMD_GRAPH_ON))
    {
        return false;
    }

    Serial.println("Graphics display enabled.");

    return waitReady();
}

// --------------------------------------------------
// Status scan
// --------------------------------------------------

void scanStatus()
{
    idle();

    unsigned int ready = 0;

    Serial.println();
    Serial.println("=== STATUS SCAN ===");

    for (int i = 0; i < 20; ++i)
    {
        const uint8_t value = readStatus();

        Serial.printf(
            "%02d | 0x%02X | ",
            i + 1,
            value
        );

        printBinary(value);

        Serial.println();

        if (
            value != 0xFF &&
            (value & 0x03) == 0x03
        )
        {
            ++ready;
        }

        delay(100);
    }

    Serial.printf(
        "Ready: %u / 20\n",
        ready
    );
}

// --------------------------------------------------
// Static read mode
// --------------------------------------------------

void staticRead()
{
    idle();

    beginRead(LCD_COMMAND);

    staticReadActive = true;

    Serial.println("Static read active.");

    printStatus(busRead());

    Serial.println("Use stop to finish.");
}

// --------------------------------------------------
// Print bus levels
// --------------------------------------------------

void printBus()
{
    const uint8_t value = busRead();

    Serial.println();

    for (int i = 0; i < 8; ++i)
    {
        Serial.printf(
            "D%d | CN1 %2d | ESP D%2d | %s\n",
            i,
            i + 10,
            LCD_DATA_PINS[i],
            (value & (1U << i))
                ? "HIGH"
                : "LOW"
        );
    }

    Serial.printf(
        "BUS = 0x%02X\n",
        value
    );
}

// --------------------------------------------------
// Report operation result
// --------------------------------------------------

void report(bool success)
{
    idle();

    if (success)
    {
        Serial.println("Operation completed.");
    }
    else
    {
        Serial.println("Operation failed.");
    }

    Serial.println();
}

// --------------------------------------------------
// Help
// --------------------------------------------------

void printHelp()
{
    Serial.println();

    Serial.println("========== COMMANDS ==========");

    Serial.println("help      Command overview");
    Serial.println("idle      Bus idle");
    Serial.println("reset     Hardware reset");

    Serial.println("status    Read LCD status");
    Serial.println("scan      20 status reads");
    Serial.println("read      Static status read");
    Serial.println("bus       Show input levels");
    Serial.println("monitor   Continuous status");
    Serial.println("stop      Stop diagnostics");

    Serial.println();

    Serial.println("ram       RAM write/read test");

    Serial.println();

    Serial.println("init30    Initialize 30 columns");
    Serial.println("init40    Initialize 40 columns");

    Serial.println("text      Text 30 columns");
    Serial.println("text40    Text 40 columns");

    Serial.println("fill      All pixels on");
    Serial.println("clear     All pixels off");

    Serial.println("bars      Horizontal bars");
    Serial.println("bars40    Bars 40 columns");

    Serial.println("checker   Checkerboard");

    Serial.println("off       Disable display");

    Serial.println("==============================");
    Serial.println();
}

// --------------------------------------------------
// Serial command processor
// --------------------------------------------------

void execute(const char* s)
{
    if (!strcmp(s, "help"))
    {
        printHelp();
        return;
    }

    if (!strcmp(s, "bus"))
    {
        printBus();
        return;
    }

    // End any previous static read

    idle();

    if (!strcmp(s, "idle") ||
        !strcmp(s, "stop"))
    {
        Serial.println("Bus idle.");
    }

    else if (!strcmp(s, "reset"))
    {
        resetLCD();
    }

    else if (!strcmp(s, "status"))
    {
        printStatus(readStatus());
    }

    else if (!strcmp(s, "scan"))
    {
        scanStatus();
    }

    else if (!strcmp(s, "read"))
    {
        staticRead();
    }

    else if (!strcmp(s, "monitor"))
    {
        monitorActive = true;

        lastMonitor = millis();

        Serial.println("Monitor started.");
    }

    else if (!strcmp(s, "ram"))
    {
        report(ramTest());
    }

    else if (!strcmp(s, "init30"))
    {
        report(initLCD(30));
    }

    else if (!strcmp(s, "init40"))
    {
        report(initLCD(40));
    }

    else if (!strcmp(s, "text"))
    {
        report(textTest(30));
    }

    else if (!strcmp(s, "text40"))
    {
        report(textTest(40));
    }

    else if (!strcmp(s, "fill"))
    {
        report(
            graphicsTest(30, Pattern::FILL)
        );
    }

    else if (!strcmp(s, "clear"))
    {
        report(
            graphicsTest(30, Pattern::CLEAR)
        );
    }

    else if (!strcmp(s, "bars"))
    {
        report(
            graphicsTest(30, Pattern::BARS)
        );
    }

    else if (!strcmp(s, "bars40"))
    {
        report(
            graphicsTest(40, Pattern::BARS)
        );
    }

    else if (!strcmp(s, "checker"))
    {
        report(
            graphicsTest(30, Pattern::CHECKER)
        );
    }

    else if (!strcmp(s, "off"))
    {
        report(cmd(CMD_DISPLAY_OFF));
    }

    else
    {
        Serial.println("Unknown command.");
        Serial.println("Use help.");
    }
}

}

// --------------------------------------------------
// ESP32 setup
// --------------------------------------------------

void setup()
{
    Serial.begin(115200);

    busInput();

    pinMode(LCD_RESET, OUTPUT);
    digitalWrite(LCD_RESET, RESET_ACTIVE);

    pinMode(LCD_CE, OUTPUT);
    digitalWrite(LCD_CE, CE_INACTIVE);

    pinMode(LCD_WR, OUTPUT);
    digitalWrite(LCD_WR, WR_INACTIVE);

    pinMode(LCD_RD, OUTPUT);
    digitalWrite(LCD_RD, RD_INACTIVE);

    pinMode(LCD_CD, OUTPUT);
    digitalWrite(LCD_CD, LCD_COMMAND);

    delay(200);

    resetLCD();

    Serial.println();
    Serial.println("================================");
    Serial.println(" ESP32 NELY 240x128 T6963C");
    Serial.println("================================");

    Serial.printf(
        " Firmware V%s\n",
        VERSION
    );

    Serial.println(" Bidirectional interface");
    Serial.println(" Status polling enabled");
    Serial.println(" RAM diagnostics enabled");
    Serial.println("================================");

    printHelp();
}

// --------------------------------------------------
// ESP32 main loop
// --------------------------------------------------

void loop()
{
    static char line[32];

    static size_t n = 0;

    static bool overflow = false;

    while (Serial.available())
    {
        int c = Serial.read();

        if (c == '\r' || c == '\n')
        {
            if (overflow)
            {
                Serial.println("Command too long.");
            }
            else if (n > 0)
            {
                line[n] = '\0';

                execute(line);
            }

            n = 0;
            overflow = false;
        }
        else if (c >= 32 && c <= 126)
        {
            if (n < sizeof(line) - 1)
            {
                line[n++] = static_cast<char>(c);
            }
            else
            {
                overflow = true;
            }
        }
    }

    if (
        monitorActive &&
        millis() - lastMonitor >= 1000
    )
    {
        lastMonitor = millis();

        const uint8_t value = readStatus();

        Serial.printf(
            "STATUS 0x%02X | ",
            value
        );

        printBinary(value);

        Serial.printf(
            " | STA0=%d STA1=%d STA5=%d\n",
            value & 1,
            (value >> 1) & 1,
            (value >> 5) & 1
        );
    }

    delay(1);
}