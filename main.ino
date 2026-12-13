#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <VL53L0X.h>

//Example code needs to be changed
// ============================================================================
// LEVELCORE TANK & HARDWARE CONFIGURATION (EDIT THESE VALUES FOR YOUR TANK)
// ============================================================================
#define ONE_WIRE_BUS 2 // DS18B20 DATA pin (with 4.7k ohm pull-up to 5V)

// Tank physical dimensions in INCHES (top-mounted ToF sensor measuring down)
const float TANK_LENGTH_IN = 39.8f; // Length in inches
const float TANK_WIDTH_IN = 30.8f;  // Width in inches (used if geometric area is applied)
const float TANK_HEIGHT_IN = 23.0f; // Internal usable liquid height in inches

// Direct total capacity in LITERS (used to scale/calibrate exact tank capacity)
// Example: ~462.02 L for 39.8 x 30.8 x 23.0 in, or enter your exact measured/rated liters
const float TANK_TOTAL_LITERS = 462.02f;

// Set true to scale volume proportionally to TANK_TOTAL_LITERS (recommended when
// tank capacity is specified directly in liters); set false for pure geometric
// (Length * Width * Height) cubic-inch-to-liter conversion.
const bool USE_DIRECT_TOTAL_LITERS = true;

// Sensor-to-liquid-surface calibration in MILLIMETERS (VL53L0X/VL53L1X outputs mm)
// TOF_EMPTY_MM = distance from sensor face to bottom/empty datum (in mm)
// TOF_FULL_MM  = distance from sensor face to max full liquid level (in mm)
const float TOF_EMPTY_MM = 584.2f; // ~23.0 inches * 25.4 mm/in
const float TOF_FULL_MM = 25.4f;   // ~1.0 inch below sensor face

// ============================================================================
// PERIPHERALS & GLOBALS
// ============================================================================
LiquidCrystal_I2C lcd(0x27, 16, 2); // Common I2C LCD addresses: 0x27 or 0x3F
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature tempSensor(&oneWire);
VL53L0X tofSensor;

bool tofOk = false;
bool tempOk = false;

uint8_t detectLcdAddress()
{
    for (uint8_t addr = 0x20; addr <= 0x3F; addr++)
    {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0)
        {
            return addr;
        }
    }
    return 0x27;
}

void showBootError(const char *line1, const char *line2)
{
    Serial.print(F("[BOOT ERROR] "));
    Serial.print(line1);
    Serial.print(F(" | "));
    Serial.println(line2);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(line1);
    lcd.setCursor(0, 1);
    lcd.print(line2);
}

bool checkToFSensor()
{
    tofSensor.setTimeout(500);
    if (!tofSensor.init())
    {
        return false;
    }
    tofSensor.setMeasurementTimingBudget(33000); // ~33 ms budget for steady readings
    uint16_t testDist = tofSensor.readRangeSingleMillimeters();
    if (tofSensor.timeoutOccurred() || testDist == 0 || testDist >= 8190)
    {
        return false;
    }
    return true;
}

bool checkTempSensor()
{
    tempSensor.begin();
    tempSensor.setResolution(12);
    if (tempSensor.getDeviceCount() == 0)
    {
        return false;
    }
    tempSensor.requestTemperatures();
    float t = tempSensor.getTempCByIndex(0);
    if (t == DEVICE_DISCONNECTED_C || t < -55.0f || t > 125.0f)
    {
        return false;
    }
    return true;
}

float computeLiquidLiters(float distMm)
{
    // Clamp measured distance between full (top) and empty (bottom) bounds
    float minMm = min(TOF_FULL_MM, TOF_EMPTY_MM);
    float maxMm = max(TOF_FULL_MM, TOF_EMPTY_MM);
    float clampedMm = constrain(distMm, minMm, maxMm);

    // Convert ToF distance (mm) to liquid height in inches (0.0 to TANK_HEIGHT_IN)
    float spanMm = max(1.0f, maxMm - minMm);
    float fillFraction = (maxMm - clampedMm) / spanMm; // 0.0 = empty, 1.0 = full
    float liquidHeightIn = fillFraction * TANK_HEIGHT_IN;

    if (USE_DIRECT_TOTAL_LITERS)
    {
        return fillFraction * TANK_TOTAL_LITERS;
    }
    else
    {
        // 1 cubic inch = 16.387064 cm^3 = 0.016387064 liters
        float volumeIn3 = TANK_LENGTH_IN * TANK_WIDTH_IN * liquidHeightIn;
        return volumeIn3 * 0.016387064f;
    }
}

void setup()
{
    Serial.begin(9600);
    Wire.begin();

    uint8_t lcdAddr = detectLcdAddress();
    lcd = LiquidCrystal_I2C(lcdAddr, 16, 2);
    lcd.init();
    lcd.backlight();

    // 1. Show minor boot info & product name LevelCore
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("LevelCore v1.0"));
    lcd.setCursor(0, 1);
    lcd.print(F("Booting..."));

    Serial.println(F("========================================"));
    Serial.println(F("Product : LevelCore"));
    Serial.println(F("MCU     : Arduino Nano v3"));
    Serial.print(F("Tank    : "));
    Serial.print(TANK_LENGTH_IN, 1);
    Serial.print(F("x"));
    Serial.print(TANK_WIDTH_IN, 1);
    Serial.print(F("x"));
    Serial.print(TANK_HEIGHT_IN, 1);
    Serial.print(F(" in | Cap: "));
    Serial.print(TANK_TOTAL_LITERS, 2);
    Serial.println(F(" L"));
    Serial.println(F("========================================"));
    delay(1200);

    // 2. Check attached peripherals (ToF + DS18B20)
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("Checking ToF &"));
    lcd.setCursor(0, 1);
    lcd.print(F("Temp sensors..."));
    delay(600);

    tofOk = checkToFSensor();
    tempOk = checkTempSensor();

    if (!tofOk && !tempOk)
    {
        showBootError("ERR: ToF & Temp", "Check I2C & D2");
        while (true)
        {
            delay(1000);
        }
    }
    if (!tofOk)
    {
        showBootError("ERR: ToF Sensor", "Check A4/A5/PWR");
        while (true)
        {
            delay(1000);
        }
    }
    if (!tempOk)
    {
        showBootError("ERR: Temp Sensor", "Check D2 & 4.7k");
        while (true)
        {
            delay(1000);
        }
    }

    // Both peripherals passed boot check
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("LevelCore Ready"));
    lcd.setCursor(0, 1);
    lcd.print(F("ToF:OK  Temp:OK"));
    Serial.println(F("[BOOT CHECK] ToF: OK | DS18B20: OK"));
    delay(1200);
}

void loop()
{
    uint16_t rawMm = tofSensor.readRangeSingleMillimeters();
    bool tofValid = !tofSensor.timeoutOccurred() && rawMm > 0 && rawMm < 8190;

    tempSensor.requestTemperatures();
    float tempC = tempSensor.getTempCByIndex(0);
    bool tempValid = (tempC != DEVICE_DISCONNECTED_C && tempC > -55.0f && tempC < 125.0f);

    if (!tofValid || !tempValid)
    {
        if (!tofValid && !tempValid)
        {
            showBootError("ERR: Read ToF/Tmp", "Bus fault");
        }
        else if (!tofValid)
        {
            showBootError("ERR: ToF Read", "Check ToF wiring");
        }
        else
        {
            showBootError("ERR: Temp Read", "Check D2 probe");
        }
        delay(1000);
        return;
    }

    float liters = computeLiquidLiters((float)rawMm);

    // Line 1: Level in Liters (e.g., "Vol: 245.6 L    ")
    char line1[17];
    char volBuf[8];
    dtostrf(liters, 5, 1, volBuf);
    snprintf(line1, sizeof(line1), "Vol: %s L", volBuf);

    // Line 2: Temperature in Celsius (e.g., "Temp: 24.5 C    ")
    char line2[17];
    char tmpBuf[8];
    dtostrf(tempC, 4, 1, tmpBuf);
    snprintf(line2, sizeof(line2), "Temp: %s C", tmpBuf);

    lcd.setCursor(0, 0);
    lcd.print(line1);
    lcd.print(F("    "));

    lcd.setCursor(0, 1);
    lcd.print(line2);
    lcd.print(F("    "));

    Serial.print(F("Distance: "));
    Serial.print(rawMm);
    Serial.print(F(" mm | Liquid: "));
    Serial.print(liters, 2);
    Serial.print(F(" L | Temp: "));
    Serial.print(tempC, 2);
    Serial.println(F(" C"));

    delay(500);
}