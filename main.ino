#include <Wire.h>
#include <EEPROM.h>
#include <U8g2lib.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <VL53L0X.h>

//Author: Ali Wains

// --- Pin & Bus Definitions (Arduino Nano v3 / ATmega328P) ---
// I2C: A4 (SDA), A5 (SCL) -> 0.96" SSD1306 OLED (0x3C) + VL53L0X ToF (0x29)
#define ONE_WIRE_PIN 2 // D2 -> DS18B20 temperature probe (optional; 4.7k pull-up to 5V)
#define SERIAL_BAUD 9600

// --- EEPROM Configuration Constants ---
#define EEPROM_ADDR 0
#define CONFIG_MAGIC 0x4C // 'L'
#define CONFIG_VERSION 1
#define TANK_NAME_MAX_LEN 32
#define CMD_BUF_LEN 96

struct TankConfig
{
    uint8_t magic;
    uint8_t version;
    char name[TANK_NAME_MAX_LEN + 1];
    float floorDistanceMm;
    float litersPerMm;
    uint8_t checksum;
};

// Page-buffered 128x64 HW I2C SSD1306 (128 B buffer vs 1024 B in full framebuffer)
// Change U8G2_R0 to U8G2_R2 if the screen mounts upside down in your enclosure.
U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, /* reset=*/U8X8_PIN_NONE);

OneWire oneWire(ONE_WIRE_PIN);
DallasTemperature tempSensor(&oneWire);
VL53L0X tofSensor;

TankConfig cfg;
bool configValid = false;
bool tofReady = false;
bool tempReady = false;
uint16_t scrollTick = 0;
char cmdBuf[CMD_BUF_LEN];
uint8_t cmdLen = 0;

uint8_t calcChecksum(const TankConfig &c)
{
    const uint8_t *p = reinterpret_cast<const uint8_t *>(&c);
    uint8_t xorSum = 0;
    for (size_t i = 0; i < sizeof(TankConfig) - sizeof(c.checksum); i++)
    {
        xorSum ^= p[i];
    }
    return xorSum;
}

void drawOled4Lines(const char *line1, const char *line2, const char *line3, const char *line4)
{
    u8g2.firstPage();
    do
    {
        u8g2.setFont(u8g2_font_7x13B_tr);
        u8g2.drawStr(0, 13, line1);

        u8g2.setFont(u8g2_font_7x13_tr);
        u8g2.drawStr(0, 30, line2);
        u8g2.drawStr(0, 46, line3);
        u8g2.drawStr(0, 62, line4);
    } while (u8g2.nextPage());
}

void showError(const char *line1, const char *line2)
{
    drawOled4Lines("LevelCore ERR", line1, line2, "Check wiring");
}

void saveConfigToEeprom(TankConfig &c)
{
    c.magic = CONFIG_MAGIC;
    c.version = CONFIG_VERSION;
    c.checksum = calcChecksum(c);
    EEPROM.put(EEPROM_ADDR, c);
}

bool loadConfigFromEeprom(TankConfig &outCfg)
{
    TankConfig candidate;
    EEPROM.get(EEPROM_ADDR, candidate);

    if (candidate.magic != CONFIG_MAGIC || candidate.version != CONFIG_VERSION)
    {
        return false;
    }
    if (candidate.name[0] == '\0' || candidate.name[TANK_NAME_MAX_LEN] != '\0')
    {
        return false;
    }
    if (isnan(candidate.floorDistanceMm) || isnan(candidate.litersPerMm) ||
        candidate.floorDistanceMm <= 0.0f || candidate.litersPerMm <= 0.0f)
    {
        return false;
    }
    if (calcChecksum(candidate) != candidate.checksum)
    {
        return false;
    }

    outCfg = candidate;
    return true;
}

void printConfigSummary()
{
    Serial.print(F("CFG OK | Name: "));
    Serial.print(cfg.name);
    Serial.print(F(" | FloorMm: "));
    Serial.print(cfg.floorDistanceMm, 2);
    Serial.print(F(" | L/mm: "));
    Serial.println(cfg.litersPerMm, 5);
}

// Expected format: CFG:<name>:<floorDistanceMm>:<litersPerMm>
bool parseAndApplyConfig(char *line)
{
    if (strncmp(line, "CFG:", 4) != 0)
    {
        return false;
    }

    char *payload = line + 4;
    char *firstColon = strchr(payload, ':');
    if (!firstColon)
    {
        Serial.println(F("ERR: Use CFG:<name>:<floorMm>:<litersPerMm>"));
        return true;
    }

    char *secondColon = strchr(firstColon + 1, ':');
    if (!secondColon)
    {
        Serial.println(F("ERR: Missing <litersPerMm>"));
        return true;
    }

    *firstColon = '\0';
    *secondColon = '\0';

    const char *namePart = payload;
    const char *floorPart = firstColon + 1;
    const char *ratePart = secondColon + 1;

    size_t nameLen = strlen(namePart);
    if (nameLen == 0 || nameLen > TANK_NAME_MAX_LEN)
    {
        Serial.println(F("ERR: Name must be 1..32 chars"));
        return true;
    }

    float floorMm = strtof(floorPart, nullptr);
    float rateLpm = strtof(ratePart, nullptr);
    if (isnan(floorMm) || isnan(rateLpm) || floorMm <= 0.0f || rateLpm <= 0.0f)
    {
        Serial.println(F("ERR: Invalid numeric values"));
        return true;
    }

    TankConfig nextCfg;
    memset(&nextCfg, 0, sizeof(TankConfig));
    strncpy(nextCfg.name, namePart, TANK_NAME_MAX_LEN);
    nextCfg.name[TANK_NAME_MAX_LEN] = '\0';
    nextCfg.floorDistanceMm = floorMm;
    nextCfg.litersPerMm = rateLpm;

    saveConfigToEeprom(nextCfg);
    configValid = loadConfigFromEeprom(cfg);

    if (configValid)
    {
        scrollTick = 0;
        printConfigSummary();
    }
    else
    {
        Serial.println(F("ERR: EEPROM write verify failed"));
    }
    return true;
}

void handleSerialConfig()
{
    while (Serial.available() > 0)
    {
        char ch = static_cast<char>(Serial.read());
        if (ch == '\r')
        {
            continue;
        }
        if (ch == '\n')
        {
            cmdBuf[cmdLen] = '\0';
            if (cmdLen > 0)
            {
                parseAndApplyConfig(cmdBuf);
            }
            cmdLen = 0;
        }
        else if (cmdLen < CMD_BUF_LEN - 1)
        {
            cmdBuf[cmdLen++] = ch;
        }
        else
        {
            cmdLen = 0;
            Serial.println(F("ERR: Command too long"));
        }
    }
}

void formatTankNameLine(char *outBuf, size_t outSize, const char *name, uint16_t tick)
{
    // 7x13 font fits ~18 characters per 128px line
    const uint8_t winWidth = 18;
    size_t n = strlen(name);

    if (n <= winWidth)
    {
        snprintf(outBuf, outSize, "%-18s", name);
        return;
    }

    size_t span = n + 3;
    size_t offset = (tick / 2) % span;
    for (uint8_t i = 0; i < winWidth; i++)
    {
        size_t idx = (offset + i) % span;
        outBuf[i] = (idx < n) ? name[idx] : ' ';
    }
    outBuf[winWidth] = '\0';
}

void setup()
{
    Serial.begin(SERIAL_BAUD);
    Wire.begin();

    // Stage 1: Boot splash on OLED
    u8g2.begin();
    drawOled4Lines("LevelCore", "v1.4 Booting...", "Init OLED & I2C", "Wait...");

    // Stage 2: Load tank configuration from EEPROM
    configValid = loadConfigFromEeprom(cfg);
    if (!configValid)
    {
        drawOled4Lines("LevelCore", "NO EEPROM CFG", "Send CFG: via", "Serial 9600");
        Serial.println(F("WARN: No valid TankConfig. Send CFG:<name>:<floorMm>:<litersPerMm>"));
    }
    else
    {
        drawOled4Lines("LevelCore", cfg.name, "CFG Loaded OK", "Starting sensors");
        printConfigSummary();
    }
    delay(800);

    // Stage 3: Sensor Init (VL53L0X required/checked; DS18B20 optional)
    tofSensor.setTimeout(500);
    tofReady = tofSensor.init();
    if (tofReady)
    {
        tofSensor.startContinuous(100);
    }

    tempSensor.begin();
    tempReady = (tempSensor.getDeviceCount() > 0);

    char statusName[19];
    formatTankNameLine(statusName, sizeof(statusName),
                       configValid ? cfg.name : "Unconfigured", 0);

    char rfLine[20];
    snprintf(rfLine, sizeof(rfLine), "RangeFinder: %s", tofReady ? "OK" : "Fail");

    char tempStatusLine[20];
    snprintf(tempStatusLine, sizeof(tempStatusLine), "Temperate: %s", tempReady ? "OK" : "Fail");

    drawOled4Lines("LevelCore", statusName, rfLine, tempStatusLine);

    Serial.print(F("INIT | "));
    Serial.print(rfLine);
    Serial.print(F(" | "));
    Serial.println(tempStatusLine);

    delay(1000);
}

void loop()
{
    handleSerialConfig();

    // Stage 4A: Unprovisioned state (waiting for valid CFG: command)
    if (!configValid)
    {
        drawOled4Lines("LevelCore", "UNPROVISIONED", "Vol: --.-- L", "Temp: --.- C");
        Serial.println(F("LevelCore | UNPROVISIONED | Send CFG:<name>:<floorMm>:<litersPerMm>"));
        delay(400);
        return;
    }

    // Stage 4B: Sensor acquisition & validation
    uint16_t rawMm = tofReady ? tofSensor.readRangeContinuousMillimeters() : 0;
    bool tofValid = tofReady && !tofSensor.timeoutOccurred() && rawMm > 0 && rawMm < 8190;

    float tempC = NAN;
    bool tempValid = false;
    if (tempReady)
    {
        tempSensor.requestTemperatures();
        tempC = tempSensor.getTempCByIndex(0);
        tempValid = (tempC != DEVICE_DISCONNECTED_C && tempC > -55.0f && tempC < 125.0f);
    }

    // Stage 4C: Sensor fault screen (ToF always checked; Temp only checked if present at boot)
    bool hasFault = !tofValid || (tempReady && !tempValid);
    if (hasFault)
    {
        if (!tofValid && tempReady && !tempValid)
        {
            showError("ToF & Temp ERR", "Check I2C & D2");
        }
        else if (!tofValid)
        {
            showError("ToF Read ERR", "Check A4/A5/PWR");
        }
        else
        {
            showError("Temp Read ERR", "Check D2 & 4.7k");
        }
        delay(500);
        return;
    }

    // Stage 4D: Volume math (unclamped above floorDistanceMm; 0 L at/below floor)
    float liquidHeightMm = cfg.floorDistanceMm - (float)rawMm;
    if (liquidHeightMm < 0.0f)
    {
        liquidHeightMm = 0.0f;
    }
    float liters = liquidHeightMm * cfg.litersPerMm;

    char nameLine[19];
    formatTankNameLine(nameLine, sizeof(nameLine), cfg.name, scrollTick++);

    char volBuf[10];
    char volLine[20];
    dtostrf(liters, 0, 2, volBuf);
    snprintf(volLine, sizeof(volLine), "Vol: %s L", volBuf);

    char tempLine[20];
    if (tempReady && tempValid)
    {
        char tmpBuf[8];
        dtostrf(tempC, 0, 1, tmpBuf);
        snprintf(tempLine, sizeof(tempLine), "Temp: %s C", tmpBuf);
    }
    else
    {
        snprintf(tempLine, sizeof(tempLine), "Temp: --.- C");
    }

    // Stage 4E: Normal 4-line telemetry display
    drawOled4Lines("LevelCore", nameLine, volLine, tempLine);
    delay(400);
}