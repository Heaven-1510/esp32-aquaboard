# AquaBoard — ESP32 Aquarium Automation Controller

[![Compile ESP32 Firmware](https://github.com/Heaven-1510/esp32-aquaboard/actions/workflows/compile.yml/badge.svg)](https://github.com/Heaven-1510/esp32-aquaboard/actions/workflows/compile.yml)
[![Release](https://img.shields.io/github/v/release/Heaven-1510/esp32-aquaboard)](https://github.com/Heaven-1510/esp32-aquaboard/releases)
[![License: MIT](https://img.shields.io/badge/License-MIT-3fe0ff.svg)](LICENSE)

**AquaBoard** (`v1.2.0`) is a self-hosted ESP32 controller for a 4-socket aquarium power strip with a waterproof DS18B20 temperature probe and DS3231 real-time clock. It serves a glassmorphic, animated underwater web app directly from flash (`PROGMEM`)—no external server, cloud account, or LittleFS UI upload required.

## Features

- **4-Channel Relay Control** — Independent manual toggles and daily schedules (supports overnight windows) for lights, CO2 solenoid, and a spare socket.
- **Automatic Heater Thermostat** — Enable in **Config**, pick any of the 4 sockets as the heater output, and set custom **Turn ON below (°C)** / **Turn OFF at (°C)** thresholds with a minimum `0.2 °C` hysteresis band.
  - Locks out conflicting schedules on the assigned heater socket.
  - **Safety cutoff:** Forces the heater socket **OFF** on boot until a valid reading arrives, and cuts power after 3 consecutive failed probe reads (~6 s).
  - **Water-change pause:** Tap the heater tile to open a quick control sheet to pause/resume auto mode (resets back to auto on reboot).
- **Animated Underwater Web UI & Login Screen** — Swimming fish, jellyfish, light rays, bubbles, swaying plants, glowing orbiting gauge beads, amber heating glow, and live 24-hour RAM temperature chart with heater threshold lines.
- **Matching Wi-Fi Setup Hotspot** — Always-on AP (`aquaboard control v2`) with a captive portal using the same animated reef theme for Wi-Fi scanning, offline switch/heater config, OTA uploads, and factory reset.
- **Accurate Timekeeping** — DS3231 battery-backed RTC synced via NTP (IST `UTC+5:30` by default) plus manual device-clock sync when offline.
- **Diagnostics & Reliability** — Pin read-back fault detection, restart history (last 10 resets with reason & timestamp), RAM/flash/probe health stats, session auth with rate limiting, and NVS state persistence (`Preferences`).
- **Dual OTA Updates** — Upload `.ino.bin` straight from the browser (`Update` tab) or flash over Wi-Fi from the Arduino IDE (`ArduinoOTA`).

## Hardware & Wiring

| Component | ESP32 Pin | Notes |
| --- | --- | --- |
| Relay IN1–IN4 | `GPIO 33, 26, 27, 32` | Active-low 4-ch relay module (`VCC` 5V/VIN, common `GND`) |
| DS18B20 Data | `GPIO 4` | 4.7 kΩ pull-up resistor to `3.3V` |
| DS3231 SDA / SCL | `GPIO 21 / 22` | `VCC` `3.3V`, `GND` |

> Adjust `RELAY_ACTIVE_LOW` or `TZ_OFFSET_SEC` / `setenv("TZ", ...)` in [aquaboard_v2.ino](aquaboard_v2/aquaboard_v2.ino) if your relay board or timezone differs.

## Project Structure

```text
aquaboard_v2/
├── aquaboard_v2.ino   # ESP32 firmware, web server, scheduler, heater thermostat, OTA
├── webpage.h          # Main AquaBoard web app (PROGMEM)
├── portal.h           # Wi-Fi setup hotspot captive portal (PROGMEM, reuses icons & animations)
├── icons.h            # SVG icon sprite & underwater scene artwork
└── animations.h       # CSS keyframes & aquarium/heater motion
```

`portal.h`, `webpage.h`, `icons.h`, and `animations.h` live in header files so Arduino's sketch preprocessor (`ctags`) skips their embedded JavaScript raw string literals.

## Getting Started

### 1. Arduino IDE Setup
- **Board:** `ESP32 Dev Module` (or `DOIT ESP32 DEVKIT V1`)
- **Partition Scheme:** `Default 4MB with spiffs`
- **Libraries** (install via Library Manager):
  - `ArduinoJson` (v7)
  - `OneWire`
  - `DallasTemperature`
  - `RTClib` (Adafruit)

### 2. Configure Credentials Before Flashing
Open `aquaboard_v2/aquaboard_v2.ino` and update:
- `AP_PASS` — replace `"CHANGE_ME_8PLUS"` with your own hotspot & `ArduinoOTA` password (8+ characters for WPA2).
- Default web login is `admin` / `aquaboard` — change it immediately in **Config → Login account**.

### 3. Flash & Connect
1. Open `aquaboard_v2/aquaboard_v2.ino` in Arduino IDE and upload over USB.
2. Join the ESP32 hotspot **`aquaboard control v2`** using your `AP_PASS`.
3. Select your 2.4 GHz home Wi-Fi network in the setup portal and connect.
4. Rejoin your home Wi-Fi and open the IP address shown (also printed on Serial Monitor at `115200` baud).

*(Optional: upload `icon-192.png`, `apple-touch-icon.png`, and `manifest.webmanifest` to LittleFS via `POST /api/fsupload` for PWA home-screen shortcut icons.)*

## Safety Notice

This project controls AC mains sockets via relay modules. Use properly rated enclosures, strain relief, fuses/MCB protection, and double-check all high-voltage wiring before powering up. Always test the heater thermostat and sensor-disconnect cutoff with a low-voltage load first.

## License

Released under the [MIT License](LICENSE).
