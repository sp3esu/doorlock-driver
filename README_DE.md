🌍 **Sprache:** [English](README.md) | [Español](README_ES.md) | [中文](README_ZH.md) | [Deutsch](README_DE.md) | [Français](README_FR.md) | [Português](README_PT.md) | [Polski](README_PL.md)

---

# Dual-RFID-Kartenleser Zugangskontrollsystem

ESP32-basiertes Zugangskontrollsystem mit zwei RFID-Kartenlesern für die Verwaltung von zwei Türen. Bietet webbasierte Administration, WiFi-Konfiguration mit AP-Fallback und OTA-Firmware-Updates.

## Funktionen

- Zwei RDM6300 125KHz RFID-Kartenleser
- Unabhängige Türzugangskontrolle mit konfigurierbarer Entsperrdauer
- OLED-Statusanzeige mit IP-Adresse und Türzuständen
- Webbasiertes Verwaltungspanel mit Authentifizierung
- Kartenlernmodus über Web-Interface
- WiFi-Stationsmodus mit automatischem AP-Fallback für die Einrichtung
- Over-The-Air (OTA) Firmware-Updates

## Hardware-Anforderungen

| Komponente | Anzahl | Hinweise |
|------------|--------|----------|
| ESP32 Dev Board | 1 | Jeder ESP32 mit 4MB Flash |
| RDM6300 RFID-Leser | 2 | 125KHz Leser |
| SSD1306 OLED-Display | 1 | 128x64 I2C (0,96") |
| Relaismodul | 2 | Für Elektromagnetschlösser |
| Elektromagnetschloss | 2 | 12V empfohlen |
| Netzteil | 1 | 12V für Schlösser, 5V/3.3V für ESP32 |

### Pin-Konfiguration

| ESP32 Pin | Funktion | Hinweise |
|-----------|----------|----------|
| GPIO16 | Leser 1 RX | Mit RDM6300 TX verbinden |
| GPIO17 | Leser 2 RX | Mit RDM6300 TX verbinden |
| GPIO18 | Tür 1 Schloss | LOW = entsperrt |
| GPIO19 | Tür 2 Schloss | LOW = entsperrt |
| GPIO21 | OLED SDA | I2C Daten |
| GPIO22 | OLED SCL | I2C Takt |
| GPIO2 | Status-LED | Eingebaute LED |

### RDM6300 Modul-Pinbelegung

```
+---------------------------+
|       RDM6300 Modul       |
|                           |
|  P1          P2       P3  |
| [TX RX]   [ANT1 ANT2] [+5V GND]
|                           |
+---------------------------+

P1: Kommunikation    P2: Antenne    P3: Stromversorgung
  1 - TX               1 - ANT1       1 - VCC (+5V)
  2 - RX (unbenutzt)   2 - ANT2       2 - GND
```

Hinweis: Schließen Sie die mitgelieferte Spulenantenne an ANT1 und ANT2 an (Polarität ist egal).

### Verkabelung

```
ESP32                RDM6300 Leser 1
-----                ---------------
GPIO16 <------------ TX
GND    <------------ GND
VIN(5V)<------------ VCC

ESP32                RDM6300 Leser 2
-----                ---------------
GPIO17 <------------ TX
GND    <------------ GND
VIN(5V)<------------ VCC

ESP32                Relaismodul (pro Tür)
-----                ---------------------
GPIO18/19 ---------> IN
GND       ---------> GND

ESP32                SSD1306 OLED (128x64)
-----                ---------------------
GPIO21    ---------> SDA
GPIO22    ---------> SCL
3.3V      ---------> VCC
GND       ---------> GND
```

## Kompilieren & Hochladen

### Voraussetzungen

- [PlatformIO](https://platformio.org/) CLI oder IDE-Erweiterung

### Befehle

```bash
# Kompilieren
pio run

# Über USB hochladen
pio run --target upload

# Über OTA hochladen (nach initialem USB-Upload)
pio run -e ota --target upload

# Serielle Ausgabe überwachen
pio device monitor

# Build bereinigen
pio run --target clean
```

## OTA (Over-The-Air) Updates

Nach dem initialen USB-Upload können Sie die Firmware drahtlos aktualisieren.

### Voraussetzungen

- ESP32 mit Ihrem WiFi-Netzwerk verbunden (nicht im AP-Modus)
- Computer im selben Netzwerk

### Verwendung

```bash
# Mit mDNS-Hostname
pio run -e ota --target upload

# Mit IP-Adresse (falls mDNS nicht funktioniert)
pio run -e ota --target upload --upload-port 192.168.x.x
```

### Konfiguration

OTA-Einstellungen in `src/config.h`:

| Einstellung | Standard | Beschreibung |
|-------------|----------|--------------|
| `OTA_HOSTNAME` | `cardreader` | mDNS-Name (`cardreader.local`) |
| `OTA_PASSWORD` | `ota_secret_123` | Authentifizierungspasswort |
| `OTA_PORT` | `3232` | OTA-Server-Port |

Das Passwort muss in `src/config.h` und `platformio.ini` übereinstimmen.

### Verhalten

- OTA ist nur im Stationsmodus aktiv (im AP-Modus deaktiviert)
- Status-LED leuchtet während des Updates
- Gerät startet nach erfolgreichem Update automatisch neu
- Kartenleser funktionieren bis zum Beginn des Flash-Schreibvorgangs

## Web-Panel

### Zugang

- **Stationsmodus:** `http://<geräte-ip>` (IP im seriellen Monitor prüfen)
- **AP-Modus:** `http://192.168.4.1`

### Standard-Anmeldedaten

| Einstellung | Wert |
|-------------|------|
| Benutzername | `admin` |
| Passwort | `admin123` |

### Funktionen

- Systemstatus anzeigen (WiFi, Karten, Türen)
- Tür-Entsperrdauer konfigurieren (1-30 Sekunden)
- Karten hinzufügen/entfernen mit türspezifischen Zugriffsrechten
- Kartenlernmodus (Karte am Leser scannen, um ID zu erfassen)
- Türentriegelung testen
- WiFi-Anmeldedaten konfigurieren

## Ersteinrichtung

1. **Einschalten** - Gerät startet im AP-Modus, wenn kein WiFi konfiguriert ist
2. **Mit AP verbinden** - SSID: `CardReader-Setup`, Passwort: `cardreader123`
3. **Web-Panel öffnen** - Zu `http://192.168.4.1` navigieren
4. **WiFi konfigurieren** - Ihre Netzwerk-Anmeldedaten eingeben
5. **Neustart** - Gerät verbindet sich mit Ihrem WiFi
6. **Panel aufrufen** - Im seriellen Monitor angezeigte Geräte-IP verwenden

## API-Endpunkte

| Endpunkt | Methode | Beschreibung |
|----------|---------|--------------|
| `/` | GET | Web-Panel HTML |
| `/api/status` | GET | Systemstatus JSON |
| `/api/config` | GET/POST | Türzeit-Einstellungen |
| `/api/wifi` | POST | WiFi-Anmeldedaten speichern |
| `/api/cards` | GET/POST/DELETE | Kartenverwaltung |
| `/api/learn/1` | POST | Lernen an Leser 1 starten |
| `/api/learn/2` | POST | Lernen an Leser 2 starten |
| `/api/learn/status` | GET | Lernmodus-Status |
| `/api/learn/cancel` | POST | Lernmodus abbrechen |
| `/api/test/door1` | POST | Tür 1 Entsperrung testen |
| `/api/test/door2` | POST | Tür 2 Entsperrung testen |

## Konfiguration

Alle Einstellungen in `src/config.h`:

### Web-Authentifizierung
```cpp
#define WEB_USERNAME "admin"
#define WEB_PASSWORD "admin123"
```

### WiFi AP-Modus
```cpp
#define AP_SSID "CardReader-Setup"
#define AP_PASSWORD "cardreader123"
#define WIFI_CONNECT_TIMEOUT 10000  // 10 Sekunden
```

### Betriebsparameter
```cpp
#define LEARNING_MODE_TIMEOUT 30000  // 30 Sekunden
#define MAX_CARDS 100
```

## Speicher

Verwendet ESP32 NVS (Non-Volatile Storage):

| Namespace | Daten |
|-----------|-------|
| `wifi` | SSID, Passwort |
| `doors` | Entsperrdauern |
| `cards` | Kartendatenbank (max. 100) |

## Fehlerbehebung

| Problem | Lösung |
|---------|--------|
| AP nicht gefunden | Nach `CardReader-Setup` Netzwerk suchen |
| Karte nicht erkannt | RDM6300-Verkabelung prüfen (TX zu GPIO16/17) |
| Tür entsperrt nicht | Relais-Verkabelung überprüfen, Kartenberechtigungen prüfen |
| WiFi verbindet nicht | 2,4GHz-Netzwerk sicherstellen (ESP32 unterstützt kein 5GHz) |
| OTA-Upload fehlgeschlagen | Selbes Netzwerk prüfen, Passwort verifizieren, IP statt mDNS versuchen |
| OTA: "Auth Failed" | Passwort-Unterschied zwischen config.h und platformio.ini |

## Speicherverbrauch

```
RAM:   16,5% (54KB von 320KB)
Flash: 50,7% (997KB von 1,9MB)
```

## Lizenz

MIT
