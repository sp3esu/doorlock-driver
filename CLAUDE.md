# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

Dual RFID card reader access control system for ESP32. Controls two doors via electromagnetic locks based on card authorization. Features web-based management and WiFi configuration with AP fallback mode.

## Build Commands

```bash
# Build the project
pio run

# Upload firmware to ESP32
pio run --target upload

# Monitor serial output (115200 baud)
pio device monitor

# Build, upload, and monitor in one command
pio run --target upload && pio device monitor

# Clean build artifacts
pio run --target clean
```

## Hardware Configuration

### Board & Framework
- **Board:** ESP32 Development Board (esp32dev)
- **Framework:** Arduino
- **Serial Port:** `/dev/cu.usbserial-0001` (macOS)
- **Monitor Baud Rate:** 115200

### Pin Configuration

All pins are configurable in `src/config.h`:

```
ESP32 Pin    Function              Notes
---------    --------              -----
GPIO16       Reader 1 RX (UART1)   Connect to RDM6300 TX
GPIO17       Reader 2 RX (UART2)   Connect to RDM6300 TX
GPIO18       Door 1 Lock           LOW = unlock, needs relay/driver
GPIO19       Door 2 Lock           LOW = unlock, needs relay/driver
GPIO21       OLED SDA (I2C)        Connect to SSD1306 SDA
GPIO22       OLED SCL (I2C)        Connect to SSD1306 SCL
GPIO2        Status LED            Built-in LED (AP mode indicator)
```

### Wiring Diagram

```
ESP32          RDM6300 Reader 1       ESP32          RDM6300 Reader 2
------         ----------------       ------         ----------------
GPIO16 ------> TX                     GPIO17 ------> TX
GND ---------> GND                    GND ---------> GND
VIN(5V) ----> VCC                     VIN(5V) ----> VCC

ESP32          Door Lock 1            ESP32          Door Lock 2
------         -----------            ------         -----------
GPIO18 ------> Relay IN               GPIO19 ------> Relay IN
GND ---------> Relay GND              GND ---------> Relay GND

ESP32          SSD1306 OLED (128x64)
------         ---------------------
GPIO21 ------> SDA
GPIO22 ------> SCL
3.3V --------> VCC
GND ---------> GND

Note: Electromagnetic locks require relay modules or transistor drivers.
ESP32 GPIO cannot directly drive electromagnetic locks (current too high).
```

## Architecture

### Source Files

| File | Description |
|------|-------------|
| `src/main.cpp` | Main application with all logic (WiFi, web server, card readers, door control) |
| `src/config.h` | All configurable constants (pins, timeouts, credentials) |
| `src/webui.h` | Embedded HTML/CSS/JS for web panel (PROGMEM) |
| `platformio.ini` | Build configuration and dependencies |

### Key Components

1. **WiFi Manager** - Station mode with AP fallback
2. **Web Server** - Configuration UI and REST API
3. **Card Readers** - Dual RDM6300 on UART1/UART2
4. **Door Control** - Non-blocking timers for unlock duration
5. **OLED Display** - SSD1306 128x64 showing IP and door status
6. **Storage** - Preferences library (NVS) for persistent config

### Storage Structure

Uses ESP32 Preferences (NVS) with three namespaces:

| Namespace | Keys | Purpose |
|-----------|------|---------|
| `wifi` | `ssid`, `pass` | WiFi credentials |
| `doors` | `door1_time`, `door2_time` | Unlock duration (1-30s) |
| `cards` | `count`, `data` | Card database (max 10 cards) |

## Web Panel API

### Endpoints

| Endpoint | Method | Description |
|----------|--------|-------------|
| `/` | GET | Serve web panel HTML |
| `/api/status` | GET | System status (WiFi, cards, doors) |
| `/api/config` | GET/POST | Door timing settings |
| `/api/wifi` | POST | Save WiFi credentials (triggers reboot) |
| `/api/cards` | GET/POST/DELETE | Card CRUD operations |
| `/api/learn/1` | POST | Start learning mode for reader 1 |
| `/api/learn/2` | POST | Start learning mode for reader 2 |
| `/api/learn/status` | GET | Learning mode status |
| `/api/learn/cancel` | POST | Cancel learning mode |
| `/api/test/door1` | POST | Test unlock door 1 |
| `/api/test/door2` | POST | Test unlock door 2 |

### Example API Responses

```json
// GET /api/status
{
  "apMode": false,
  "ssid": "MyNetwork",
  "ip": "192.168.1.100",
  "cardCount": 3,
  "maxCards": 10,
  "door1Time": 5,
  "door2Time": 5,
  "door1Unlocked": false,
  "door2Unlocked": false
}

// GET /api/cards
[
  {"id": 12345678, "door1": true, "door2": false, "active": true},
  {"id": 87654321, "door1": true, "door2": true, "active": true}
]
```

## Dependencies

| Library | Version | Purpose |
|---------|---------|---------|
| rdm6300 | 2.0.0 | 125KHz RFID reader interface |
| U8g2 | 2.35.19 | SSD1306 OLED display driver |
| WiFi | Built-in | ESP32 WiFi connectivity |
| WebServer | Built-in | HTTP server |
| Preferences | Built-in | NVS key-value storage |

## Configuration Constants

All configuration is centralized in `src/config.h`:

```cpp
// Web UI Authentication
#define WEB_USERNAME "admin"
#define WEB_PASSWORD "admin123"

// Pin Configuration
#define READER1_RX_PIN 16
#define READER2_RX_PIN 17
#define DOOR1_PIN 18
#define DOOR2_PIN 19
#define STATUS_LED_PIN 2

// WiFi AP Mode
#define AP_SSID "CardReader-Setup"
#define AP_PASSWORD "cardreader123"
#define WIFI_CONNECT_TIMEOUT 10000      // 10 seconds

// Operating Parameters
#define LEARNING_MODE_TIMEOUT 30000     // 30 seconds
#define MAX_CARDS 10
#define SERIAL_BAUD 115200
#define RFID_BAUD 9600

// OLED Display (SSD1306 128x64 via I2C)
#define DISPLAY_SDA_PIN 21
#define DISPLAY_SCL_PIN 22
#define DISPLAY_I2C_ADDRESS 0x3C        // Some modules use 0x3D
#define DISPLAY_UPDATE_INTERVAL 250     // ms
```

## Web UI Authentication

The web panel is protected with HTTP Basic Authentication. Default credentials:
- **Username:** `admin`
- **Password:** `admin123`

To change credentials, edit `WEB_USERNAME` and `WEB_PASSWORD` in `src/config.h` and rebuild.

## Operation Flow

### First Boot / No WiFi

1. Device boots, finds no WiFi credentials
2. Starts AP mode (`CardReader-Setup` / `cardreader123`)
3. Connect to AP, navigate to `http://192.168.4.1`
4. Enter home WiFi credentials in web panel
5. Device reboots and connects to configured WiFi

### Normal Operation

1. Device connects to configured WiFi
2. Web panel available at device IP
3. Card scans on reader 1 → check access → unlock door 1
4. Card scans on reader 2 → check access → unlock door 2
5. Doors auto-lock after configured timeout

### Adding Cards

1. Open web panel
2. Click "Learn on Reader 1" or "Learn on Reader 2"
3. Scan new card within 30 seconds
4. Card ID appears, select door permissions
5. Click "Add Card"

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Can't connect to AP | Ensure `CardReader-Setup` network visible, password is `cardreader123` |
| Card not detected | Check RDM6300 wiring (TX→GPIO16/17), verify 5V power |
| Door doesn't unlock | Check relay wiring, verify card has access in web panel |
| WiFi won't connect | Verify credentials, check 2.4GHz network (ESP32 doesn't support 5GHz) |
| Web panel won't load | Check IP address in serial monitor, ensure same network |

## Memory Usage

```
RAM:   ~14% (45KB of 320KB)
Flash: ~62% (813KB of 1.3MB)
```

Plenty of headroom for additional features.
