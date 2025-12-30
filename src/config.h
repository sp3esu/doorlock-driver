#ifndef CONFIG_H
#define CONFIG_H

// ============================================================================
// WEB UI AUTHENTICATION
// ============================================================================
#define WEB_USERNAME "admin"
#define WEB_PASSWORD "admin123"

// ============================================================================
// PIN CONFIGURATION
// ============================================================================
#define READER1_RX_PIN 16      // UART1 RX for Reader 1
#define READER2_RX_PIN 17      // UART2 RX for Reader 2
#define DOOR1_PIN 18           // Door 1 lock output (LOW = unlock)
#define DOOR2_PIN 19           // Door 2 lock output (LOW = unlock)
#define STATUS_LED_PIN 2       // Built-in LED for status indication

// ============================================================================
// WIFI AP MODE SETTINGS
// ============================================================================
#define AP_SSID "CardReader-Setup"
#define AP_PASSWORD "cardreader123"
#define WIFI_CONNECT_TIMEOUT 10000  // 10 seconds

// ============================================================================
// OPERATING PARAMETERS
// ============================================================================
#define LEARNING_MODE_TIMEOUT 30000  // 30 seconds
#define MAX_CARDS 100
#define SERIAL_BAUD 115200
#define RFID_BAUD 9600

// ============================================================================
// OTA (OVER-THE-AIR) UPDATE SETTINGS
// ============================================================================
#define OTA_HOSTNAME "cardreader"           // mDNS hostname (cardreader.local)
#define OTA_PASSWORD "ota_secret_123"       // OTA authentication password
#define OTA_PORT 3232                       // Default ESP32 OTA port
#define FIRMWARE_VERSION "1.1.0"            // Display in serial output

#endif
