# LevelCore v1.4

Scalable tank-level and temperature monitoring firmware for **Arduino Nano v3 (`ATmega328P`)** using a **VL53L0X** Time-of-Flight (ToF) laser rangefinder, an optional **DS18B20** 1-Wire temperature probe, and a **0.96" `128×64` I²C SSD1306 OLED** driven via `U8g2` in page-buffered (`_1_`) mode.

Flash the same firmware across multiple units and provision each tank independently over Serial without recompiling.

---

## Hardware & Wiring

| Component | Interface / Pin | Notes |
| :--- | :--- | :--- |
| **Microcontroller** | Arduino Nano v3 (`ATmega328P`, `5V` / `16 MHz`) | `32 KB` Flash, `2 KB` SRAM, `1 KB` EEPROM |
| **0.96" OLED (`128×64`, SSD1306)** | I²C (`A4` = `SDA`, `A5` = `SCL`) | Default address `0x3C`; uses `U8g2` `_1_` page buffer (`128 B` SRAM) |
| **VL53L0X ToF Sensor** | I²C (`A4` = `SDA`, `A5` = `SCL`) | Default address `0x29`; measures distance from sensor to liquid/surface in `mm` |
| **DS18B20 Temp Probe (Optional)** | `D2` (1-Wire) | `4.7kΩ` pull-up resistor to `5V`; auto-detected at boot |
| **Serial Provisioning** | USB (`9600` baud) | Line ending set to **Newline (`\n`)** |

---

## Libraries Required

Install these via the Arduino IDE **Library Manager** (`Sketch > Include Library > Manage Libraries`):

* **U8g2** (by `oliver`)
* **VL53L0X** (by `Pololu`)
* **OneWire** (by `Paul Stoffregen`)
* **DallasTemperature** (by `Miles Burton`)

Standard Arduino headers used: `<Wire.h>` and `<EEPROM.h>`.

---

## Serial Provisioning & EEPROM Persistence

Tank settings are stored in `TankConfig` starting at EEPROM address `0` with:
* Magic byte `0x4C` (`'L'` for LevelCore)
* Schema version (`1`)
* Tank name (`1..32` characters)
* `floorDistanceMm` (`float`, sensor-to-tank-floor distance in millimeters)
* `litersPerMm` (`float`, tank volume gain per millimeter of liquid height)
* XOR `checksum`

### Provisioning Command Format

Send a single line over Serial at `9600` baud:

```text
CFG:<name>:<floorDistanceMm>:<litersPerMm>
```

Example:

```text
CFG:Tank 01 - Main:889.0:0.79086
```

* Standard USB bootloader flashing updates Flash only and **preserves EEPROM**, so provisioned tanks keep their calibration across firmware updates unless `TankConfig` or `CONFIG_VERSION` changes.
* Volume is calculated as:
  $$\text{liquidHeightMm} = \max(0,\; \text{floorDistanceMm} - \text{rawMm}), \qquad \text{liters} = \text{liquidHeightMm} \times \text{litersPerMm}$$
  *(Assumes constant cross-sectional area per millimeter of height.)*

---

## OLED Display Stages

All screens render 4 lines on the `128×64` display:

| Stage | When Shown | Line 1 | Line 2 | Line 3 | Line 4 |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **1. Boot** | Start of `setup()` | `LevelCore` | `v1.4 Booting...` | `Init OLED & I2C` | `Wait...` |
| **2. Config Load** | After EEPROM read | `LevelCore` | `<cfg.name>` or `NO EEPROM CFG` | `CFG Loaded OK` or `Send CFG: via` | `Starting sensors` or `Serial 9600` |
| **3. Sensor Init** | After ToF & DS18B20 check | `LevelCore` | `<cfg.name>` or `Unconfigured` | `RangeFinder: OK/Fail` | `Temperate: OK/Fail` |
| **4A. Unprovisioned** | `loop()` without valid config | `LevelCore` | `UNPROVISIONED` | `Vol: --.-- L` | `Temp: --.- C` |
| **4C. Sensor Fault** | ToF fails (or DS18B20 fails after being detected at boot) | `LevelCore ERR` | Fault detail | Wiring hint | `Check wiring` |
| **4E. Telemetry** | Normal `loop()` operation | `LevelCore` | `<TANK_NAME>` (scrolls if `> 18` chars) | `Vol: <VOLUME_LIT> L` | `Temp: <TEMP_C> C` or `Temp: --.- C` |

* Because the **DS18B20** is optional, if no temperature probe is found at boot (`Temperate: Fail`), `loop()` continues reporting live volume and displays `Temp: --.- C` without treating the missing probe as a fault.

---

## Release Signature Verification (Ed25519)

If a release includes a detached signature file (for example `LevelCore_v1.4.ino.sig`) alongside `LevelCore_v1.4.ino`, verify it against the published public key (`levelcore_ed25519.pub`) using OpenSSL:

```bash
openssl pkeyutl -verify \
  -pubin \
  -inkey levelcore_ed25519.pub \
  -rawin \
  -in LevelCore_v1.4.ino \
  -sigfile LevelCore_v1.4.ino.sig
```

Expected output on an unmodified file: `Signature Verified Successfully`.

---

## License

This project is licensed under the **MIT License** — see [LICENSE](LICENSE) for details.