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
#define DOOR1_PIN 18           // Door 1 lock output
#define DOOR2_PIN 19           // Door 2 lock output
#define DEFAULT_DOOR1_OPEN LOW // Default state to unlock door 1 (LOW=active-low relay)
#define DEFAULT_DOOR2_OPEN LOW // Default state to unlock door 2 (LOW=active-low relay)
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
// DOOR NAMING
// ============================================================================
#define MAX_DOOR_NAME_LENGTH 25      // Max chars for door name (24 + null)
#define DEFAULT_DOOR1_NAME "Door 1"
#define DEFAULT_DOOR2_NAME "Door 2"

// ============================================================================
// OTA (OVER-THE-AIR) UPDATE SETTINGS
// ============================================================================
#define OTA_HOSTNAME "cardreader"           // mDNS hostname (cardreader.local)
#define OTA_PASSWORD "ota_secret_123"       // OTA authentication password
#define OTA_PORT 3232                       // Default ESP32 OTA port
#define FIRMWARE_VERSION "1.2.0"            // Display in serial output

// ============================================================================
// NTP TIME SETTINGS
// ============================================================================
#define NTP_SERVER "pool.ntp.org"
#define NTP_GMT_OFFSET 3600              // UTC+1 (Poland standard time CET)
#define NTP_DAYLIGHT_OFFSET 3600         // +1h for daylight saving (CEST)

// ============================================================================
// ACCESS LOGGING SETTINGS
// ============================================================================
#define LOG_FILE_PATH "/access.log"
#define LOG_MAX_SIZE 65536               // 64KB max log file size
#define LOG_BUFFER_COUNT 10              // Flush buffer after N entries
#define LOG_FLUSH_INTERVAL 60000         // Force flush every 60 seconds (ms)
#define LOG_QUEUE_SIZE 20                // Number of log entries in queue

// ============================================================================
// FREERTOS TASK SETTINGS
// ============================================================================
#define RFID_TASK_STACK_SIZE 4096        // Stack size for RFID task (Core 1)
#define WIFI_TASK_STACK_SIZE 8192        // Stack size for WiFi/Web task (Core 0)
#define LOG_TASK_STACK_SIZE 4096         // Stack size for log flush task (Core 0)
#define DISPLAY_TASK_STACK_SIZE 4096     // Stack size for display task (Core 0)
#define RFID_TASK_PRIORITY 2             // Higher priority for time-critical RFID
#define WIFI_TASK_PRIORITY 1             // Normal priority for web server
#define LOG_TASK_PRIORITY 0              // Lowest priority for background logging
#define DISPLAY_TASK_PRIORITY 0          // Lowest priority for display updates

// ============================================================================
// OLED DISPLAY SETTINGS (SSD1306 128x64 via I2C)
// ============================================================================
#define DISPLAY_SDA_PIN 21               // I2C SDA (ESP32 default)
#define DISPLAY_SCL_PIN 22               // I2C SCL (ESP32 default)
#define DISPLAY_I2C_ADDRESS 0x3C         // Default SSD1306 address (some use 0x3D)
#define DISPLAY_UPDATE_INTERVAL 250      // ms between display refreshes

#endif
