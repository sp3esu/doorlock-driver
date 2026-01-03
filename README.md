🌍 **Language:** [English](README.md) | [Español](README_ES.md) | [中文](README_ZH.md) | [Deutsch](README_DE.md) | [Français](README_FR.md) | [Português](README_PT.md) | [Polski](README_PL.md)

---

# Dual RFID Card Reader Access Control System

ESP32-based access control system with dual RFID card readers for two-door management. Features web-based administration, WiFi configuration with AP fallback, and OTA firmware updates.

## Features

- Dual RDM6300 125KHz RFID card readers
- Independent door access control with configurable unlock duration
- OLED status display showing IP address and door states
- Web-based management panel with authentication
- Card learning mode via web interface
- WiFi station mode with automatic AP fallback for setup
- Over-The-Air (OTA) firmware updates

## Hardware Requirements

| Component | Quantity | Notes |
|-----------|----------|-------|
| ESP32 Dev Board | 1 | Any ESP32 with 4MB flash |
| RDM6300 RFID Reader | 2 | 125KHz readers |
| SSD1306 OLED Display | 1 | 128x64 I2C (0.96") |
| Relay Module | 2 | For electromagnetic locks |
| Electromagnetic Lock | 2 | 12V recommended |
| Power Supply | 1 | 12V for locks, 5V/3.3V for ESP32 |

### Pin Configuration

| ESP32 Pin | Function | Notes |
|-----------|----------|-------|
| GPIO16 | Reader 1 RX | Connect to RDM6300 TX |
| GPIO17 | Reader 2 RX | Connect to RDM6300 TX |
| GPIO18 | Door 1 Lock | LOW = unlock |
| GPIO19 | Door 2 Lock | LOW = unlock |
| GPIO21 | OLED SDA | I2C Data |
| GPIO22 | OLED SCL | I2C Clock |
| GPIO2 | Status LED | Built-in LED |

### RDM6300 Module Pinout

```
+---------------------------+
|       RDM6300 Module      |
|                           |
|  P1          P2       P3  |
| [TX RX]   [ANT1 ANT2] [+5V GND]
|                           |
+---------------------------+

P1: Communication    P2: Antenna    P3: Power
  1 - TX               1 - ANT1       1 - VCC (+5V)
  2 - RX (unused)      2 - ANT2       2 - GND
```

Note: Connect the included coil antenna to ANT1 and ANT2 (polarity doesn't matter).

### Wiring

```
ESP32                RDM6300 Reader 1
-----                ----------------
GPIO16 <------------ TX
GND    <------------ GND
VIN(5V)<------------ VCC

ESP32                RDM6300 Reader 2
-----                ----------------
GPIO17 <------------ TX
GND    <------------ GND
VIN(5V)<------------ VCC

ESP32                Relay Module (per door)
-----                ----------------------
GPIO18/19 ---------> IN
GND       ---------> GND

ESP32                SSD1306 OLED (128x64)
-----                ---------------------
GPIO21    ---------> SDA
GPIO22    ---------> SCL
3.3V      ---------> VCC
GND       ---------> GND
```

## Build & Upload

### Prerequisites

- [PlatformIO](https://platformio.org/) CLI or IDE extension

### Commands

```bash
# Build
pio run

# Upload via USB
pio run --target upload

# Upload via OTA (after initial USB upload)
pio run -e ota --target upload

# Monitor serial output
pio device monitor

# Clean build
pio run --target clean
```

## OTA (Over-The-Air) Updates

After the initial USB upload, you can update firmware wirelessly.

### Requirements

- ESP32 connected to your WiFi network (not in AP mode)
- Computer on the same network

### Usage

```bash
# Using mDNS hostname
pio run -e ota --target upload

# Using IP address (if mDNS doesn't work)
pio run -e ota --target upload --upload-port 192.168.x.x
```

### Configuration

OTA settings in `src/config.h`:

| Setting | Default | Description |
|---------|---------|-------------|
| `OTA_HOSTNAME` | `cardreader` | mDNS name (`cardreader.local`) |
| `OTA_PASSWORD` | `ota_secret_123` | Authentication password |
| `OTA_PORT` | `3232` | OTA server port |

The password must match in both `src/config.h` and `platformio.ini`.

### Behavior

- OTA is only active in Station mode (disabled in AP mode)
- Status LED turns ON during update
- Device auto-reboots after successful update
- Card readers continue working until flash write begins

## Web Panel

### Access

- **Station Mode:** `http://<device-ip>` (check serial monitor for IP)
- **AP Mode:** `http://192.168.4.1`

### Default Credentials

| Setting | Value |
|---------|-------|
| Username | `admin` |
| Password | `admin123` |

### Features

- View system status (WiFi, cards, doors)
- Configure door unlock duration (1-30 seconds)
- Add/remove cards with per-door access permissions
- Card learning mode (scan card on reader to capture ID)
- Test door unlock
- Configure WiFi credentials

## Initial Setup

1. **Power on** - Device starts in AP mode if no WiFi configured
2. **Connect to AP** - SSID: `CardReader-Setup`, Password: `cardreader123`
3. **Open web panel** - Navigate to `http://192.168.4.1`
4. **Configure WiFi** - Enter your network credentials
5. **Reboot** - Device connects to your WiFi
6. **Access panel** - Use device IP shown in serial monitor

## API Endpoints

| Endpoint | Method | Description |
|----------|--------|-------------|
| `/` | GET | Web panel HTML |
| `/api/status` | GET | System status JSON |
| `/api/config` | GET/POST | Door timing settings |
| `/api/wifi` | POST | Save WiFi credentials |
| `/api/cards` | GET/POST/DELETE | Card management |
| `/api/learn/1` | POST | Start learning on reader 1 |
| `/api/learn/2` | POST | Start learning on reader 2 |
| `/api/learn/status` | GET | Learning mode status |
| `/api/learn/cancel` | POST | Cancel learning mode |
| `/api/test/door1` | POST | Test unlock door 1 |
| `/api/test/door2` | POST | Test unlock door 2 |

## Configuration

All settings in `src/config.h`:

### Web Authentication
```cpp
#define WEB_USERNAME "admin"
#define WEB_PASSWORD "admin123"
```

### WiFi AP Mode
```cpp
#define AP_SSID "CardReader-Setup"
#define AP_PASSWORD "cardreader123"
#define WIFI_CONNECT_TIMEOUT 10000  // 10 seconds
```

### Operating Parameters
```cpp
#define LEARNING_MODE_TIMEOUT 30000  // 30 seconds
#define MAX_CARDS 100
```

## Storage

Uses ESP32 NVS (Non-Volatile Storage):

| Namespace | Data |
|-----------|------|
| `wifi` | SSID, password |
| `doors` | Unlock durations |
| `cards` | Card database (max 100) |

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Can't find AP | Look for `CardReader-Setup` network |
| Card not detected | Check RDM6300 wiring (TX to GPIO16/17) |
| Door won't unlock | Verify relay wiring, check card permissions |
| WiFi won't connect | Ensure 2.4GHz network (ESP32 doesn't support 5GHz) |
| OTA upload fails | Check same network, verify password, try IP instead of mDNS |
| OTA: "Auth Failed" | Password mismatch between config.h and platformio.ini |

## Memory Usage

```
RAM:   16.5% (54KB of 320KB)
Flash: 50.7% (997KB of 1.9MB)
```

## License

MIT
