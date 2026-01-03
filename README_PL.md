🌍 **Język:** [English](README.md) | [Español](README_ES.md) | [中文](README_ZH.md) | [Deutsch](README_DE.md) | [Français](README_FR.md) | [Português](README_PT.md) | [Polski](README_PL.md)

---

# System Kontroli Dostępu z Dwoma Czytnikami Kart RFID

System kontroli dostępu oparty na ESP32 z dwoma czytnikami kart RFID do zarządzania dwojgiem drzwi. Posiada panel administracyjny przez przeglądarkę, konfigurację WiFi z trybem awaryjnym AP oraz aktualizacje firmware OTA.

## Funkcje

- Dwa czytniki kart RFID RDM6300 125KHz
- Niezależna kontrola dostępu do drzwi z konfigurowalnym czasem odblokowania
- Wyświetlacz OLED pokazujący adres IP i stan drzwi
- Panel zarządzania przez przeglądarkę z uwierzytelnianiem
- Tryb uczenia kart przez interfejs webowy
- Tryb stacji WiFi z automatycznym przełączaniem na AP w przypadku braku połączenia
- Aktualizacje firmware bezprzewodowo (OTA)

## Wymagania Sprzętowe

| Komponent | Ilość | Uwagi |
|-----------|-------|-------|
| Płytka ESP32 Dev | 1 | Dowolny ESP32 z 4MB flash |
| Czytnik RFID RDM6300 | 2 | Czytniki 125KHz |
| Wyświetlacz OLED SSD1306 | 1 | 128x64 I2C (0.96") |
| Moduł przekaźnika | 2 | Do zamków elektromagnetycznych |
| Zamek elektromagnetyczny | 2 | Zalecane 12V |
| Zasilacz | 1 | 12V do zamków, 5V/3.3V do ESP32 |

### Konfiguracja Pinów

| Pin ESP32 | Funkcja | Uwagi |
|-----------|---------|-------|
| GPIO16 | RX Czytnika 1 | Podłącz do TX RDM6300 |
| GPIO17 | RX Czytnika 2 | Podłącz do TX RDM6300 |
| GPIO18 | Zamek Drzwi 1 | LOW = odblokowany |
| GPIO19 | Zamek Drzwi 2 | LOW = odblokowany |
| GPIO21 | OLED SDA | Dane I2C |
| GPIO22 | OLED SCL | Zegar I2C |
| GPIO2 | Dioda LED statusu | Wbudowana dioda LED |

### Pinout Modułu RDM6300

```
+---------------------------+
|       Moduł RDM6300       |
|                           |
|  P1          P2       P3  |
| [TX RX]   [ANT1 ANT2] [+5V GND]
|                           |
+---------------------------+

P1: Komunikacja      P2: Antena     P3: Zasilanie
  1 - TX               1 - ANT1       1 - VCC (+5V)
  2 - RX (nieużywany)  2 - ANT2       2 - GND
```

Uwaga: Podłącz dołączoną antenę cewkową do ANT1 i ANT2 (polaryzacja nie ma znaczenia).

### Schemat Połączeń

```
ESP32                Czytnik RDM6300 1
-----                -----------------
GPIO16 <------------ TX
GND    <------------ GND
VIN(5V)<------------ VCC

ESP32                Czytnik RDM6300 2
-----                -----------------
GPIO17 <------------ TX
GND    <------------ GND
VIN(5V)<------------ VCC

ESP32                Moduł przekaźnika (dla każdych drzwi)
-----                -----------------------------------
GPIO18/19 ---------> IN
GND       ---------> GND

ESP32                Wyświetlacz OLED SSD1306 (128x64)
-----                ---------------------------------
GPIO21    ---------> SDA
GPIO22    ---------> SCL
3.3V      ---------> VCC
GND       ---------> GND
```

## Kompilacja i Wgrywanie

### Wymagania

- [PlatformIO](https://platformio.org/) CLI lub rozszerzenie do IDE

### Polecenia

```bash
# Kompilacja
pio run

# Wgrywanie przez USB
pio run --target upload

# Wgrywanie przez OTA (po pierwszym wgraniu przez USB)
pio run -e ota --target upload

# Monitor portu szeregowego
pio device monitor

# Czyszczenie kompilacji
pio run --target clean
```

## OTA (Aktualizacje Bezprzewodowe)

Po pierwszym wgraniu przez USB możesz aktualizować firmware bezprzewodowo.

### Wymagania

- ESP32 podłączony do sieci WiFi (nie w trybie AP)
- Komputer w tej samej sieci

### Użycie

```bash
# Używając nazwy mDNS
pio run -e ota --target upload

# Używając adresu IP (jeśli mDNS nie działa)
pio run -e ota --target upload --upload-port 192.168.x.x
```

### Konfiguracja

Ustawienia OTA w `src/config.h`:

| Ustawienie | Domyślnie | Opis |
|------------|-----------|------|
| `OTA_HOSTNAME` | `cardreader` | Nazwa mDNS (`cardreader.local`) |
| `OTA_PASSWORD` | `ota_secret_123` | Hasło uwierzytelniające |
| `OTA_PORT` | `3232` | Port serwera OTA |

Hasło musi być takie samo w `src/config.h` i `platformio.ini`.

### Zachowanie

- OTA jest aktywne tylko w trybie Stacji (wyłączone w trybie AP)
- Dioda LED statusu świeci się podczas aktualizacji
- Urządzenie automatycznie restartuje się po udanej aktualizacji
- Czytniki kart działają do momentu rozpoczęcia zapisu do pamięci flash

## Panel Webowy

### Dostęp

- **Tryb Stacji:** `http://<adres-ip-urządzenia>` (sprawdź IP w monitorze portu szeregowego)
- **Tryb AP:** `http://192.168.4.1`

### Domyślne Dane Logowania

| Ustawienie | Wartość |
|------------|---------|
| Nazwa użytkownika | `admin` |
| Hasło | `admin123` |

### Funkcje

- Podgląd statusu systemu (WiFi, karty, drzwi)
- Konfiguracja czasu odblokowania drzwi (1-30 sekund)
- Dodawanie/usuwanie kart z uprawnieniami dostępu do poszczególnych drzwi
- Tryb uczenia kart (zeskanuj kartę na czytniku, aby pobrać ID)
- Testowe odblokowanie drzwi
- Konfiguracja danych WiFi

## Pierwsza Konfiguracja

1. **Włącz zasilanie** - Urządzenie uruchamia się w trybie AP, jeśli WiFi nie jest skonfigurowane
2. **Połącz się z AP** - SSID: `CardReader-Setup`, Hasło: `cardreader123`
3. **Otwórz panel webowy** - Przejdź do `http://192.168.4.1`
4. **Skonfiguruj WiFi** - Wprowadź dane swojej sieci
5. **Uruchom ponownie** - Urządzenie łączy się z Twoim WiFi
6. **Wejdź na panel** - Użyj adresu IP urządzenia widocznego w monitorze portu szeregowego

## Endpointy API

| Endpoint | Metoda | Opis |
|----------|--------|------|
| `/` | GET | Panel webowy HTML |
| `/api/status` | GET | Status systemu JSON |
| `/api/config` | GET/POST | Ustawienia czasów drzwi |
| `/api/wifi` | POST | Zapisz dane WiFi |
| `/api/cards` | GET/POST/DELETE | Zarządzanie kartami |
| `/api/learn/1` | POST | Rozpocznij uczenie na czytniku 1 |
| `/api/learn/2` | POST | Rozpocznij uczenie na czytniku 2 |
| `/api/learn/status` | GET | Status trybu uczenia |
| `/api/learn/cancel` | POST | Anuluj tryb uczenia |
| `/api/test/door1` | POST | Testowe odblokowanie drzwi 1 |
| `/api/test/door2` | POST | Testowe odblokowanie drzwi 2 |

## Konfiguracja

Wszystkie ustawienia w `src/config.h`:

### Uwierzytelnianie Panelu Webowego
```cpp
#define WEB_USERNAME "admin"
#define WEB_PASSWORD "admin123"
```

### Tryb AP WiFi
```cpp
#define AP_SSID "CardReader-Setup"
#define AP_PASSWORD "cardreader123"
#define WIFI_CONNECT_TIMEOUT 10000  // 10 sekund
```

### Parametry Operacyjne
```cpp
#define LEARNING_MODE_TIMEOUT 30000  // 30 sekund
#define MAX_CARDS 100
```

## Przechowywanie Danych

Używa ESP32 NVS (Non-Volatile Storage):

| Przestrzeń nazw | Dane |
|-----------------|------|
| `wifi` | SSID, hasło |
| `doors` | Czasy odblokowania |
| `cards` | Baza kart (max 100) |

## Rozwiązywanie Problemów

| Problem | Rozwiązanie |
|---------|-------------|
| Nie mogę znaleźć AP | Szukaj sieci `CardReader-Setup` |
| Karta nie jest wykrywana | Sprawdź okablowanie RDM6300 (TX do GPIO16/17) |
| Drzwi się nie otwierają | Sprawdź okablowanie przekaźnika i uprawnienia karty |
| WiFi się nie łączy | Upewnij się, że to sieć 2.4GHz (ESP32 nie obsługuje 5GHz) |
| Wgrywanie OTA nie działa | Sprawdź tę samą sieć, zweryfikuj hasło, spróbuj IP zamiast mDNS |
| OTA: "Auth Failed" | Niezgodność hasła między config.h a platformio.ini |

## Zużycie Pamięci

```
RAM:   16.5% (54KB z 320KB)
Flash: 50.7% (997KB z 1.9MB)
```

## Licencja

MIT
