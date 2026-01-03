#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <rdm6300.h>
#include <ArduinoOTA.h>
#include <LittleFS.h>
#include <time.h>
#include <vector>
#include <U8g2lib.h>
#include <Wire.h>
#include "webui.h"
#include "config.h"

// ============================================================================
// DATA STRUCTURES
// ============================================================================
struct CardEntry {
  uint32_t tagId;
  uint8_t doorAccess;  // bit 0 = door1, bit 1 = door2
  bool active;
  char name[8];        // 7 chars + null terminator
};

// Log entry for queue-based non-blocking logging
struct LogEntry {
  char timestamp[20];
  uint32_t cardId;
  char cardName[8];
  uint8_t door;
  bool granted;
};

// ============================================================================
// FREERTOS SYNCHRONIZATION
// ============================================================================
SemaphoreHandle_t cardsMutex = NULL;      // Protects cards[], cardCount
SemaphoreHandle_t doorStateMutex = NULL;  // Protects door unlock states
SemaphoreHandle_t learningMutex = NULL;   // Protects learning mode variables

// Task handles
TaskHandle_t rfidTaskHandle = NULL;
TaskHandle_t wifiTaskHandle = NULL;
TaskHandle_t logFlushTaskHandle = NULL;
TaskHandle_t displayTaskHandle = NULL;

// OLED Display (SSD1306 128x64 via I2C)
U8G2_SSD1306_128X64_NONAME_F_HW_I2C display(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

// Log queue for non-blocking logging
QueueHandle_t logQueue = NULL;

// ============================================================================
// GLOBAL STATE
// ============================================================================
// WiFi
bool isAPMode = false;
String storedSSID = "";
String storedPassword = "";

// Card storage
CardEntry cards[MAX_CARDS];
uint8_t cardCount = 0;

// Door settings
uint8_t door1UnlockTime = 5;  // seconds (1-30)
uint8_t door2UnlockTime = 5;  // seconds (1-30)
char door1Name[MAX_DOOR_NAME_LENGTH];
char door2Name[MAX_DOOR_NAME_LENGTH];

// Door open states (true = HIGH/active-high relay, false = LOW/active-low relay)
bool door1OpenHigh = false;
bool door2OpenHigh = false;

// Helper functions to get actual GPIO values for door control
inline int getDoor1Open() { return door1OpenHigh ? HIGH : LOW; }
inline int getDoor1Close() { return door1OpenHigh ? LOW : HIGH; }
inline int getDoor2Open() { return door2OpenHigh ? HIGH : LOW; }
inline int getDoor2Close() { return door2OpenHigh ? LOW : HIGH; }

// Door state
bool door1Unlocked = false;
bool door2Unlocked = false;
unsigned long door1UnlockStart = 0;
unsigned long door2UnlockStart = 0;

// Learning mode
bool learningMode = false;
uint8_t learningReader = 0;  // 1 or 2
unsigned long learningStart = 0;
uint32_t pendingCardId = 0;

// OTA state
bool otaInProgress = false;

// NTP and Logging
bool ntpSynced = false;
unsigned long lastNtpSync = 0;
// Note: Log buffering now uses FreeRTOS queue (logQueue) for non-blocking operation

// Hardware
HardwareSerial reader1Serial(1);
HardwareSerial reader2Serial(2);
Rdm6300 reader1;
Rdm6300 reader2;
WebServer server(80);
Preferences preferences;

// ============================================================================
// STORAGE FUNCTIONS
// ============================================================================
void loadWiFiCredentials() {
  preferences.begin("wifi", true);
  storedSSID = preferences.getString("ssid", "");
  storedPassword = preferences.getString("pass", "");
  preferences.end();
  Serial.printf("Loaded WiFi: SSID='%s'\n", storedSSID.c_str());
}

void saveWiFiCredentials(const String& ssid, const String& password) {
  preferences.begin("wifi", false);
  preferences.putString("ssid", ssid);
  preferences.putString("pass", password);
  preferences.end();
  Serial.printf("Saved WiFi: SSID='%s'\n", ssid.c_str());
}

void loadDoorSettings() {
  preferences.begin("doors", true);
  door1UnlockTime = preferences.getUChar("door1_time", 5);
  door2UnlockTime = preferences.getUChar("door2_time", 5);

  // Load door names with defaults
  String name1 = preferences.getString("door1_name", DEFAULT_DOOR1_NAME);
  String name2 = preferences.getString("door2_name", DEFAULT_DOOR2_NAME);
  strncpy(door1Name, name1.c_str(), MAX_DOOR_NAME_LENGTH - 1);
  strncpy(door2Name, name2.c_str(), MAX_DOOR_NAME_LENGTH - 1);
  door1Name[MAX_DOOR_NAME_LENGTH - 1] = '\0';
  door2Name[MAX_DOOR_NAME_LENGTH - 1] = '\0';

  // Load door open states (false = LOW/default, true = HIGH)
  door1OpenHigh = preferences.getBool("door1_high", (DEFAULT_DOOR1_OPEN == HIGH));
  door2OpenHigh = preferences.getBool("door2_high", (DEFAULT_DOOR2_OPEN == HIGH));

  preferences.end();

  // Clamp values
  door1UnlockTime = constrain(door1UnlockTime, 1, 30);
  door2UnlockTime = constrain(door2UnlockTime, 1, 30);

  Serial.printf("Loaded door settings: %s=%ds (open=%s), %s=%ds (open=%s)\n",
                door1Name, door1UnlockTime, door1OpenHigh ? "HIGH" : "LOW",
                door2Name, door2UnlockTime, door2OpenHigh ? "HIGH" : "LOW");
}

void saveDoorSettings() {
  preferences.begin("doors", false);
  preferences.putUChar("door1_time", door1UnlockTime);
  preferences.putUChar("door2_time", door2UnlockTime);
  preferences.putString("door1_name", door1Name);
  preferences.putString("door2_name", door2Name);
  preferences.putBool("door1_high", door1OpenHigh);
  preferences.putBool("door2_high", door2OpenHigh);
  preferences.end();
  Serial.printf("Saved door settings: %s=%ds (open=%s), %s=%ds (open=%s)\n",
                door1Name, door1UnlockTime, door1OpenHigh ? "HIGH" : "LOW",
                door2Name, door2UnlockTime, door2OpenHigh ? "HIGH" : "LOW");
}

void loadCards() {
  preferences.begin("cards", true);
  cardCount = preferences.getUChar("count", 0);
  if (cardCount > MAX_CARDS) cardCount = MAX_CARDS;

  if (cardCount > 0) {
    preferences.getBytes("data", cards, sizeof(CardEntry) * cardCount);
    // Sanitize names for backward compatibility (old cards may have garbage)
    for (int i = 0; i < cardCount; i++) {
      bool valid = true;
      for (int j = 0; j < 7 && cards[i].name[j] != '\0'; j++) {
        if (cards[i].name[j] < 32 || cards[i].name[j] > 126) {
          valid = false;
          break;
        }
      }
      if (!valid) {
        cards[i].name[0] = '\0';
      }
      cards[i].name[7] = '\0';  // Ensure null termination
    }
  }
  preferences.end();
  Serial.printf("Loaded %d cards\n", cardCount);
}

void saveCards() {
  preferences.begin("cards", false);
  preferences.putUChar("count", cardCount);
  preferences.putBytes("data", cards, sizeof(CardEntry) * cardCount);
  preferences.end();
  Serial.printf("Saved %d cards\n", cardCount);
}

// ============================================================================
// CARD MANAGEMENT
// ============================================================================
int findCard(uint32_t tagId) {
  for (int i = 0; i < cardCount; i++) {
    if (cards[i].tagId == tagId) return i;
  }
  return -1;
}

// Sanitize name: only alphanumeric, space, underscore, hyphen
void sanitizeName(char* dest, const char* src) {
  int j = 0;
  for (int i = 0; src[i] != '\0' && j < 7; i++) {
    char c = src[i];
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
        (c >= '0' && c <= '9') || c == ' ' || c == '_' || c == '-') {
      dest[j++] = c;
    }
  }
  dest[j] = '\0';
}

// Sanitize door name: only alphanumeric, space, underscore, hyphen (max 24 chars)
void sanitizeDoorName(char* dest, const char* src, size_t maxLen) {
  size_t j = 0;
  size_t start = 0;

  // Skip leading spaces
  while (src[start] == ' ') start++;

  for (size_t i = start; src[i] != '\0' && j < maxLen - 1; i++) {
    char c = src[i];
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
        (c >= '0' && c <= '9') || c == ' ' || c == '_' || c == '-') {
      dest[j++] = c;
    }
  }

  // Trim trailing spaces
  while (j > 0 && dest[j - 1] == ' ') j--;

  dest[j] = '\0';
}

bool addCard(uint32_t tagId, uint8_t doorAccess, const char* name = "") {
  // Check if exists
  int idx = findCard(tagId);
  if (idx >= 0) {
    // Update existing
    cards[idx].doorAccess = doorAccess;
    cards[idx].active = true;
    sanitizeName(cards[idx].name, name);
    saveCards();
    return true;
  }

  // Add new
  if (cardCount >= MAX_CARDS) return false;

  cards[cardCount].tagId = tagId;
  cards[cardCount].doorAccess = doorAccess;
  cards[cardCount].active = true;
  sanitizeName(cards[cardCount].name, name);
  cardCount++;
  saveCards();
  return true;
}

bool removeCard(uint32_t tagId) {
  int idx = findCard(tagId);
  if (idx < 0) return false;

  // Shift remaining cards
  for (int i = idx; i < cardCount - 1; i++) {
    cards[i] = cards[i + 1];
  }
  cardCount--;
  saveCards();
  return true;
}

bool hasAccess(uint32_t tagId, uint8_t door) {
  int idx = findCard(tagId);
  if (idx < 0) return false;
  if (!cards[idx].active) return false;
  return (cards[idx].doorAccess & (1 << (door - 1))) != 0;
}

// ============================================================================
// DOOR CONTROL
// ============================================================================
void unlockDoor(uint8_t door) {
  if (door == 1) {
    digitalWrite(DOOR1_PIN, getDoor1Open());
    door1Unlocked = true;
    door1UnlockStart = millis();
    Serial.printf("%s UNLOCKED\n", door1Name);
  } else if (door == 2) {
    digitalWrite(DOOR2_PIN, getDoor2Open());
    door2Unlocked = true;
    door2UnlockStart = millis();
    Serial.printf("%s UNLOCKED\n", door2Name);
  }
}

void lockDoor(uint8_t door) {
  if (door == 1) {
    digitalWrite(DOOR1_PIN, getDoor1Close());
    door1Unlocked = false;
    Serial.printf("%s LOCKED\n", door1Name);
  } else if (door == 2) {
    digitalWrite(DOOR2_PIN, getDoor2Close());
    door2Unlocked = false;
    Serial.printf("%s LOCKED\n", door2Name);
  }
}

void handleDoorTimers() {
  if (xSemaphoreTake(doorStateMutex, pdMS_TO_TICKS(10)) != pdTRUE) {
    return;  // Skip this cycle if mutex not available
  }

  unsigned long now = millis();

  if (door1Unlocked && (now - door1UnlockStart >= door1UnlockTime * 1000UL)) {
    lockDoor(1);
  }

  if (door2Unlocked && (now - door2UnlockStart >= door2UnlockTime * 1000UL)) {
    lockDoor(2);
  }

  xSemaphoreGive(doorStateMutex);
}

// ============================================================================
// NTP TIME SYNC
// ============================================================================
void setupNTP() {
  if (isAPMode) {
    Serial.println("NTP disabled in AP mode");
    return;
  }

  configTime(NTP_GMT_OFFSET, NTP_DAYLIGHT_OFFSET, NTP_SERVER);

  struct tm timeinfo;
  int retries = 0;
  while (!getLocalTime(&timeinfo) && retries < 20) {
    delay(500);
    retries++;
  }

  if (retries < 20) {
    ntpSynced = true;
    lastNtpSync = millis();
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
    Serial.printf("NTP time synchronized: %s\n", buffer);
  } else {
    Serial.println("NTP sync failed - using boot-relative time");
  }
}

String getTimestamp() {
  if (ntpSynced) {
    struct tm timeinfo;
    if (getLocalTime(&timeinfo)) {
      char buffer[20];
      strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
      return String(buffer);
    }
  }
  unsigned long seconds = millis() / 1000;
  return "BOOT+" + String(seconds);
}

// ============================================================================
// ACCESS LOGGING (Queue-based non-blocking)
// ============================================================================
void checkLogRotation() {
  File file = LittleFS.open(LOG_FILE_PATH, FILE_READ);
  if (!file) return;

  size_t fileSize = file.size();
  file.close();

  if (fileSize >= LOG_MAX_SIZE) {
    if (LittleFS.exists("/access.log.1")) {
      LittleFS.remove("/access.log.1");
    }
    LittleFS.rename(LOG_FILE_PATH, "/access.log.1");
    Serial.println("Log file rotated");
  }
}

// Non-blocking log entry - called from RFID task
void addLogEntry(uint32_t cardId, uint8_t door, bool granted) {
  if (logQueue == NULL) return;

  LogEntry entry;

  // Get timestamp (fast operation)
  String ts = getTimestamp();
  strncpy(entry.timestamp, ts.c_str(), sizeof(entry.timestamp) - 1);
  entry.timestamp[sizeof(entry.timestamp) - 1] = '\0';

  entry.cardId = cardId;
  entry.door = door;
  entry.granted = granted;

  // Look up card name with mutex protection (short timeout)
  entry.cardName[0] = '\0';
  if (xSemaphoreTake(cardsMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
    int idx = findCard(cardId);
    if (idx >= 0) {
      strncpy(entry.cardName, cards[idx].name, sizeof(entry.cardName) - 1);
      entry.cardName[sizeof(entry.cardName) - 1] = '\0';
    }
    xSemaphoreGive(cardsMutex);
  }

  // Non-blocking queue send (drop if queue full - better than blocking RFID)
  if (xQueueSend(logQueue, &entry, 0) != pdTRUE) {
    Serial.println("Log queue full - entry dropped");
  }
}

// Flush all pending log entries from queue to file (called by log flush task)
void flushLogQueue() {
  if (logQueue == NULL) return;

  LogEntry entry;
  String buffer = "";
  int count = 0;

  // Drain queue entries
  while (xQueueReceive(logQueue, &entry, 0) == pdTRUE) {
    buffer += String(entry.timestamp) + "," +
              String(entry.cardId) + "," +
              String(entry.cardName) + "," +
              String(entry.door) + "," +
              (entry.granted ? "GRANTED" : "DENIED") + "\n";
    count++;

    // Flush in batches to avoid memory issues
    if (count >= LOG_BUFFER_COUNT) {
      break;
    }
  }

  if (count > 0) {
    checkLogRotation();

    File file = LittleFS.open(LOG_FILE_PATH, FILE_APPEND);
    if (file) {
      file.print(buffer);
      file.close();
      Serial.printf("Flushed %d log entries\n", count);
    } else {
      Serial.println("Failed to write log file");
    }
  }
}

// Get count of pending log entries (for API)
int getPendingLogCount() {
  if (logQueue == NULL) return 0;
  return uxQueueMessagesWaiting(logQueue);
}

// ============================================================================
// WIFI MANAGER
// ============================================================================
void startAPMode() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  isAPMode = true;

  IPAddress ip = WiFi.softAPIP();
  Serial.printf("AP Mode started. SSID: %s, IP: %s\n", AP_SSID, ip.toString().c_str());

  // Blink LED to indicate AP mode
  digitalWrite(STATUS_LED_PIN, HIGH);
}

bool connectToWiFi() {
  if (storedSSID.length() == 0) {
    Serial.println("No WiFi credentials stored");
    return false;
  }

  Serial.printf("Connecting to WiFi: %s\n", storedSSID.c_str());
  WiFi.mode(WIFI_STA);
  WiFi.begin(storedSSID.c_str(), storedPassword.c_str());

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - start > WIFI_CONNECT_TIMEOUT) {
      Serial.println("WiFi connection timeout");
      return false;
    }
    delay(100);
    Serial.print(".");
  }

  Serial.printf("\nConnected! IP: %s\n", WiFi.localIP().toString().c_str());
  isAPMode = false;
  digitalWrite(STATUS_LED_PIN, LOW);
  return true;
}

void setupWiFi() {
  loadWiFiCredentials();

  if (!connectToWiFi()) {
    startAPMode();
  }
}

// ============================================================================
// WEB SERVER HANDLERS
// ============================================================================
bool checkAuth() {
  if (!server.authenticate(WEB_USERNAME, WEB_PASSWORD)) {
    server.requestAuthentication();
    return false;
  }
  return true;
}

void handleRoot() {
  if (!checkAuth()) return;
  server.send(200, "text/html", WEBUI_HTML);
}

void handleApiStatus() {
  if (!checkAuth()) return;
  String json = "{";
  json += "\"apMode\":" + String(isAPMode ? "true" : "false") + ",";
  json += "\"ssid\":\"" + (isAPMode ? String(AP_SSID) : storedSSID) + "\",";
  json += "\"ip\":\"" + (isAPMode ? WiFi.softAPIP().toString() : WiFi.localIP().toString()) + "\",";
  json += "\"cardCount\":" + String(cardCount) + ",";
  json += "\"maxCards\":" + String(MAX_CARDS) + ",";
  json += "\"door1Time\":" + String(door1UnlockTime) + ",";
  json += "\"door2Time\":" + String(door2UnlockTime) + ",";
  json += "\"door1Name\":\"" + String(door1Name) + "\",";
  json += "\"door2Name\":\"" + String(door2Name) + "\",";
  json += "\"door1OpenHigh\":" + String(door1OpenHigh ? "true" : "false") + ",";
  json += "\"door2OpenHigh\":" + String(door2OpenHigh ? "true" : "false") + ",";
  json += "\"door1Unlocked\":" + String(door1Unlocked ? "true" : "false") + ",";
  json += "\"door2Unlocked\":" + String(door2Unlocked ? "true" : "false");
  json += "}";

  server.send(200, "application/json", json);
}

void handleApiConfig() {
  if (!checkAuth()) return;
  if (server.method() == HTTP_GET) {
    String json = "{";
    json += "\"door1Time\":" + String(door1UnlockTime) + ",";
    json += "\"door2Time\":" + String(door2UnlockTime) + ",";
    json += "\"door1Name\":\"" + String(door1Name) + "\",";
    json += "\"door2Name\":\"" + String(door2Name) + "\",";
    json += "\"door1OpenHigh\":" + String(door1OpenHigh ? "true" : "false") + ",";
    json += "\"door2OpenHigh\":" + String(door2OpenHigh ? "true" : "false");
    json += "}";
    server.send(200, "application/json", json);
  } else if (server.method() == HTTP_POST) {
    if (server.hasArg("door1Time")) {
      door1UnlockTime = constrain(server.arg("door1Time").toInt(), 1, 30);
    }
    if (server.hasArg("door2Time")) {
      door2UnlockTime = constrain(server.arg("door2Time").toInt(), 1, 30);
    }
    if (server.hasArg("door1Name")) {
      sanitizeDoorName(door1Name, server.arg("door1Name").c_str(), MAX_DOOR_NAME_LENGTH);
      if (strlen(door1Name) == 0) {
        strncpy(door1Name, DEFAULT_DOOR1_NAME, MAX_DOOR_NAME_LENGTH - 1);
      }
    }
    if (server.hasArg("door2Name")) {
      sanitizeDoorName(door2Name, server.arg("door2Name").c_str(), MAX_DOOR_NAME_LENGTH);
      if (strlen(door2Name) == 0) {
        strncpy(door2Name, DEFAULT_DOOR2_NAME, MAX_DOOR_NAME_LENGTH - 1);
      }
    }
    if (server.hasArg("door1OpenHigh")) {
      door1OpenHigh = (server.arg("door1OpenHigh") == "true" || server.arg("door1OpenHigh") == "1");
    }
    if (server.hasArg("door2OpenHigh")) {
      door2OpenHigh = (server.arg("door2OpenHigh") == "true" || server.arg("door2OpenHigh") == "1");
    }
    saveDoorSettings();
    server.send(200, "application/json", "{\"success\":true}");
  }
}

void handleApiWifi() {
  if (!checkAuth()) return;
  if (server.method() != HTTP_POST) {
    server.send(405, "application/json", "{\"error\":\"Method not allowed\"}");
    return;
  }

  String ssid = server.arg("ssid");
  String password = server.arg("password");

  if (ssid.length() == 0) {
    server.send(400, "application/json", "{\"error\":\"SSID required\"}");
    return;
  }

  saveWiFiCredentials(ssid, password);
  server.send(200, "application/json", "{\"success\":true,\"message\":\"Rebooting...\"}");

  delay(1000);
  ESP.restart();
}

void handleApiCards() {
  if (!checkAuth()) return;

  // Acquire mutex for card operations
  if (xSemaphoreTake(cardsMutex, pdMS_TO_TICKS(1000)) != pdTRUE) {
    server.send(503, "application/json", "{\"error\":\"System busy\"}");
    return;
  }

  if (server.method() == HTTP_GET) {
    String json = "[";
    for (int i = 0; i < cardCount; i++) {
      if (i > 0) json += ",";
      json += "{";
      json += "\"id\":" + String(cards[i].tagId) + ",";
      json += "\"name\":\"" + String(cards[i].name) + "\",";
      json += "\"door1\":" + String((cards[i].doorAccess & 1) ? "true" : "false") + ",";
      json += "\"door2\":" + String((cards[i].doorAccess & 2) ? "true" : "false") + ",";
      json += "\"active\":" + String(cards[i].active ? "true" : "false");
      json += "}";
    }
    json += "]";
    xSemaphoreGive(cardsMutex);
    server.send(200, "application/json", json);
  }
  else if (server.method() == HTTP_POST) {
    uint32_t tagId = strtoul(server.arg("id").c_str(), NULL, 10);
    bool door1 = server.arg("door1") == "true" || server.arg("door1") == "1";
    bool door2 = server.arg("door2") == "true" || server.arg("door2") == "1";
    String name = server.arg("name");
    uint8_t access = (door1 ? 1 : 0) | (door2 ? 2 : 0);

    if (tagId == 0) {
      xSemaphoreGive(cardsMutex);
      server.send(400, "application/json", "{\"error\":\"Invalid card ID\"}");
      return;
    }

    bool success = addCard(tagId, access, name.c_str());
    xSemaphoreGive(cardsMutex);

    if (success) {
      server.send(200, "application/json", "{\"success\":true}");
    } else {
      server.send(400, "application/json", "{\"error\":\"Card limit reached\"}");
    }
  }
  else if (server.method() == HTTP_DELETE) {
    uint32_t tagId = strtoul(server.arg("id").c_str(), NULL, 10);
    bool success = removeCard(tagId);
    xSemaphoreGive(cardsMutex);

    if (success) {
      server.send(200, "application/json", "{\"success\":true}");
    } else {
      server.send(404, "application/json", "{\"error\":\"Card not found\"}");
    }
  } else {
    xSemaphoreGive(cardsMutex);
  }
}

void handleApiLearnStart() {
  if (!checkAuth()) return;
  String path = server.uri();
  uint8_t readerNum = 0;

  if (path == "/api/learn/1") readerNum = 1;
  else if (path == "/api/learn/2") readerNum = 2;

  if (readerNum == 0) {
    server.send(400, "application/json", "{\"error\":\"Invalid reader\"}");
    return;
  }

  if (xSemaphoreTake(learningMutex, pdMS_TO_TICKS(500)) != pdTRUE) {
    server.send(503, "application/json", "{\"error\":\"System busy\"}");
    return;
  }

  learningMode = true;
  learningReader = readerNum;
  learningStart = millis();
  pendingCardId = 0;

  xSemaphoreGive(learningMutex);

  Serial.printf("Learning mode started for reader %d\n", readerNum);
  server.send(200, "application/json", "{\"success\":true}");
}

void handleApiLearnStatus() {
  if (!checkAuth()) return;

  if (xSemaphoreTake(learningMutex, pdMS_TO_TICKS(500)) != pdTRUE) {
    server.send(503, "application/json", "{\"error\":\"System busy\"}");
    return;
  }

  String json = "{";
  json += "\"active\":" + String(learningMode ? "true" : "false") + ",";
  json += "\"reader\":" + String(learningReader) + ",";
  json += "\"pendingCardId\":" + String(pendingCardId) + ",";

  if (learningMode) {
    unsigned long elapsed = millis() - learningStart;
    unsigned long remaining = (elapsed < LEARNING_MODE_TIMEOUT) ?
                              (LEARNING_MODE_TIMEOUT - elapsed) / 1000 : 0;
    json += "\"timeoutRemaining\":" + String(remaining);
  } else {
    json += "\"timeoutRemaining\":0";
  }

  json += "}";

  xSemaphoreGive(learningMutex);
  server.send(200, "application/json", json);
}

void handleApiLearnCancel() {
  if (!checkAuth()) return;

  if (xSemaphoreTake(learningMutex, pdMS_TO_TICKS(500)) != pdTRUE) {
    server.send(503, "application/json", "{\"error\":\"System busy\"}");
    return;
  }

  learningMode = false;
  learningReader = 0;
  pendingCardId = 0;

  xSemaphoreGive(learningMutex);

  Serial.println("Learning mode cancelled");
  server.send(200, "application/json", "{\"success\":true}");
}

void handleApiTestDoor() {
  if (!checkAuth()) return;
  String path = server.uri();
  uint8_t doorNum = 0;

  if (path == "/api/test/door1") doorNum = 1;
  else if (path == "/api/test/door2") doorNum = 2;

  if (doorNum == 0) {
    server.send(400, "application/json", "{\"error\":\"Invalid door\"}");
    return;
  }

  if (xSemaphoreTake(doorStateMutex, pdMS_TO_TICKS(500)) != pdTRUE) {
    server.send(503, "application/json", "{\"error\":\"System busy\"}");
    return;
  }

  unlockDoor(doorNum);
  xSemaphoreGive(doorStateMutex);

  server.send(200, "application/json", "{\"success\":true}");
}

void handleApiLogs() {
  if (!checkAuth()) return;

  int limit = server.hasArg("limit") ?
              constrain(server.arg("limit").toInt(), 1, 200) : 50;
  String filterDoor = server.arg("door");
  String filterGranted = server.arg("granted");

  // Flush queue first so we have latest entries
  flushLogQueue();

  File file = LittleFS.open(LOG_FILE_PATH, FILE_READ);
  if (!file) {
    server.send(200, "application/json", "{\"entries\":[],\"count\":0}");
    return;
  }

  // Read all lines into memory (simple approach for small files)
  std::vector<String> lines;
  while (file.available()) {
    String line = file.readStringUntil('\n');
    if (line.length() > 0) {
      lines.push_back(line);
    }
  }
  file.close();

  // Build JSON response (newest first)
  String json = "{\"entries\":[";
  int count = 0;
  bool first = true;

  for (int i = lines.size() - 1; i >= 0 && count < limit; i--) {
    String& line = lines[i];

    // Parse CSV: timestamp,cardId,name,door,result (new) or timestamp,cardId,door,result (old)
    int comma1 = line.indexOf(',');
    int comma2 = line.indexOf(',', comma1 + 1);
    int comma3 = line.indexOf(',', comma2 + 1);
    int comma4 = line.indexOf(',', comma3 + 1);

    if (comma1 < 0 || comma2 < 0 || comma3 < 0) continue;

    String ts = line.substring(0, comma1);
    String cardId = line.substring(comma1 + 1, comma2);
    String cardName, door, result;

    if (comma4 >= 0) {
      // New format: timestamp,cardId,name,door,result
      cardName = line.substring(comma2 + 1, comma3);
      door = line.substring(comma3 + 1, comma4);
      result = line.substring(comma4 + 1);
    } else {
      // Old format: timestamp,cardId,door,result
      cardName = "";
      door = line.substring(comma2 + 1, comma3);
      result = line.substring(comma3 + 1);
    }
    result.trim();

    // Apply filters
    if (filterDoor.length() > 0 && door != filterDoor) continue;
    if (filterGranted.length() > 0) {
      bool grantedVal = (result == "GRANTED");
      if ((filterGranted == "true") != grantedVal) continue;
    }

    if (!first) json += ",";
    first = false;

    json += "{\"timestamp\":\"" + ts + "\",";
    json += "\"cardId\":" + cardId + ",";
    json += "\"name\":\"" + cardName + "\",";
    json += "\"door\":" + door + ",";
    json += "\"granted\":" + String(result == "GRANTED" ? "true" : "false") + "}";
    count++;
  }

  json += "],\"count\":" + String(count) + "}";
  server.send(200, "application/json", json);
}

void handleApiLogsClear() {
  if (!checkAuth()) return;

  if (LittleFS.exists(LOG_FILE_PATH)) {
    LittleFS.remove(LOG_FILE_PATH);
  }
  if (LittleFS.exists("/access.log.1")) {
    LittleFS.remove("/access.log.1");
  }

  // Clear any pending queue entries
  if (logQueue != NULL) {
    LogEntry entry;
    while (xQueueReceive(logQueue, &entry, 0) == pdTRUE) {
      // Discard entries
    }
  }

  Serial.println("Logs cleared");
  server.send(200, "application/json", "{\"success\":true}");
}

void handleApiLogsStats() {
  if (!checkAuth()) return;

  size_t fileSize = 0;
  int entryCount = 0;

  File file = LittleFS.open(LOG_FILE_PATH, FILE_READ);
  if (file) {
    fileSize = file.size();
    while (file.available()) {
      if (file.readStringUntil('\n').length() > 0) {
        entryCount++;
      }
    }
    file.close();
  }

  String json = "{";
  json += "\"fileSize\":" + String(fileSize) + ",";
  json += "\"maxSize\":" + String(LOG_MAX_SIZE) + ",";
  json += "\"entryCount\":" + String(entryCount) + ",";
  json += "\"ntpSynced\":" + String(ntpSynced ? "true" : "false") + ",";
  json += "\"bufferedEntries\":" + String(getPendingLogCount());
  json += "}";

  server.send(200, "application/json", json);
}

void setupWebServer() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/status", HTTP_GET, handleApiStatus);
  server.on("/api/config", handleApiConfig);
  server.on("/api/wifi", HTTP_POST, handleApiWifi);
  server.on("/api/cards", handleApiCards);
  server.on("/api/learn/1", HTTP_POST, handleApiLearnStart);
  server.on("/api/learn/2", HTTP_POST, handleApiLearnStart);
  server.on("/api/learn/status", HTTP_GET, handleApiLearnStatus);
  server.on("/api/learn/cancel", HTTP_POST, handleApiLearnCancel);
  server.on("/api/test/door1", HTTP_POST, handleApiTestDoor);
  server.on("/api/test/door2", HTTP_POST, handleApiTestDoor);
  server.on("/api/logs", HTTP_GET, handleApiLogs);
  server.on("/api/logs/clear", HTTP_POST, handleApiLogsClear);
  server.on("/api/logs/stats", HTTP_GET, handleApiLogsStats);

  server.begin();
  Serial.println("Web server started");
}

// ============================================================================
// CARD READER HANDLING
// ============================================================================
void setupReaders() {
  reader1Serial.begin(RFID_BAUD, SERIAL_8N1, READER1_RX_PIN, -1);
  reader2Serial.begin(RFID_BAUD, SERIAL_8N1, READER2_RX_PIN, -1);
  reader1.begin(&reader1Serial);
  reader2.begin(&reader2Serial);
  Serial.println("Card readers initialized");
}

void processCard(uint32_t tagId, uint8_t readerNum) {
  Serial.printf("Card %lu detected on reader %d\n", tagId, readerNum);

  // Check if in learning mode (with mutex protection)
  bool inLearning = false;
  if (xSemaphoreTake(learningMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
    if (learningMode && learningReader == readerNum) {
      pendingCardId = tagId;
      learningMode = false;
      inLearning = true;
      Serial.printf("Card %lu captured in learning mode\n", tagId);
    }
    xSemaphoreGive(learningMutex);
  }

  if (inLearning) return;

  // Normal access check (with mutex protection)
  bool granted = false;
  if (xSemaphoreTake(cardsMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
    granted = hasAccess(tagId, readerNum);
    xSemaphoreGive(cardsMutex);
  }

  if (granted) {
    Serial.printf("Access GRANTED for card %lu on door %d\n", tagId, readerNum);
    // Unlock door (with mutex protection)
    if (xSemaphoreTake(doorStateMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
      unlockDoor(readerNum);
      xSemaphoreGive(doorStateMutex);
    }
  } else {
    Serial.printf("Access DENIED for card %lu on door %d\n", tagId, readerNum);
  }

  // Log the access attempt (non-blocking queue operation)
  addLogEntry(tagId, readerNum, granted);
}

void handleReaders() {
  // Check reader 1
  uint32_t tag1 = reader1.get_new_tag_id();
  if (tag1) {
    processCard(tag1, 1);
  }

  // Check reader 2
  uint32_t tag2 = reader2.get_new_tag_id();
  if (tag2) {
    processCard(tag2, 2);
  }
}

void handleLearningTimeout() {
  if (xSemaphoreTake(learningMutex, pdMS_TO_TICKS(10)) != pdTRUE) {
    return;  // Skip this cycle if mutex not available
  }

  if (learningMode && (millis() - learningStart > LEARNING_MODE_TIMEOUT)) {
    learningMode = false;
    learningReader = 0;
    Serial.println("Learning mode timeout");
  }

  xSemaphoreGive(learningMutex);
}

// ============================================================================
// OTA (OVER-THE-AIR) UPDATE
// ============================================================================
void setupOTA() {
  if (isAPMode) {
    Serial.println("OTA disabled in AP mode");
    return;
  }

  ArduinoOTA.setHostname(OTA_HOSTNAME);
  ArduinoOTA.setPort(OTA_PORT);
  ArduinoOTA.setPassword(OTA_PASSWORD);

  ArduinoOTA.onStart([]() {
    otaInProgress = true;
    digitalWrite(STATUS_LED_PIN, HIGH);
    Serial.println("OTA Start");
  });

  ArduinoOTA.onEnd([]() {
    otaInProgress = false;
    digitalWrite(STATUS_LED_PIN, LOW);
    Serial.println("\nOTA Complete - Rebooting...");
  });

  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("OTA Progress: %u%%\r", (progress / (total / 100)));
  });

  ArduinoOTA.onError([](ota_error_t error) {
    otaInProgress = false;
    digitalWrite(STATUS_LED_PIN, LOW);
    Serial.printf("OTA Error[%u]: ", error);
    if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
    else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
    else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
    else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
    else if (error == OTA_END_ERROR) Serial.println("End Failed");
  });

  ArduinoOTA.begin();
  Serial.printf("OTA ready: %s.local:%d\n", OTA_HOSTNAME, OTA_PORT);
}

// ============================================================================
// OLED DISPLAY
// ============================================================================
void setupDisplay() {
  Wire.begin(DISPLAY_SDA_PIN, DISPLAY_SCL_PIN);
  display.begin();
  display.setFont(u8g2_font_6x10_tf);
  display.clearBuffer();
  display.drawStr(10, 30, "Card Reader");
  display.drawStr(10, 45, "Initializing...");
  display.sendBuffer();
  Serial.println("OLED display initialized");
}

void updateDisplay() {
  char line1[22];  // Max 21 chars + null
  char line2[22];
  char line3[22];

  // Get network info
  if (isAPMode) {
    snprintf(line1, sizeof(line1), "Setup: %s", WiFi.softAPIP().toString().c_str());
  } else {
    snprintf(line1, sizeof(line1), "%s", WiFi.localIP().toString().c_str());
  }

  // Get door states (with mutex protection)
  bool d1Unlocked = false;
  bool d2Unlocked = false;
  char d1Name[MAX_DOOR_NAME_LENGTH];
  char d2Name[MAX_DOOR_NAME_LENGTH];

  if (xSemaphoreTake(doorStateMutex, pdMS_TO_TICKS(5)) == pdTRUE) {
    d1Unlocked = door1Unlocked;
    d2Unlocked = door2Unlocked;
    strncpy(d1Name, door1Name, sizeof(d1Name));
    strncpy(d2Name, door2Name, sizeof(d2Name));
    xSemaphoreGive(doorStateMutex);
  } else {
    // Fallback if mutex not available
    d1Unlocked = door1Unlocked;
    d2Unlocked = door2Unlocked;
    strncpy(d1Name, door1Name, sizeof(d1Name));
    strncpy(d2Name, door2Name, sizeof(d2Name));
  }

  // Ensure null termination
  d1Name[MAX_DOOR_NAME_LENGTH - 1] = '\0';
  d2Name[MAX_DOOR_NAME_LENGTH - 1] = '\0';

  // Truncate door names to fit display (12 chars max for status line)
  d1Name[12] = '\0';
  d2Name[12] = '\0';

  snprintf(line2, sizeof(line2), "%s: %s", d1Name, d1Unlocked ? "OPEN" : "LOCKED");
  snprintf(line3, sizeof(line3), "%s: %s", d2Name, d2Unlocked ? "OPEN" : "LOCKED");

  // Draw to display
  display.clearBuffer();

  // Network line (y=12 for baseline of 10pt font)
  display.setFont(u8g2_font_6x10_tf);
  display.drawStr(0, 12, line1);

  // Separator line
  display.drawHLine(0, 18, 128);

  // Door 1 status (y=36)
  display.setFont(u8g2_font_7x14_tf);
  display.drawStr(0, 36, line2);

  // Door 2 status (y=56)
  display.drawStr(0, 56, line3);

  display.sendBuffer();
}

// ============================================================================
// FREERTOS TASKS
// ============================================================================

// Display Task - runs on Core 0 (low priority for status updates)
void displayTask(void* parameter) {
  Serial.println("Display task started on Core 0");

  for (;;) {
    updateDisplay();
    vTaskDelay(pdMS_TO_TICKS(DISPLAY_UPDATE_INTERVAL));
  }
}

// RFID Task - runs on Core 1 (high priority for time-critical card reading)
void rfidTask(void* parameter) {
  Serial.println("RFID task started on Core 1");

  for (;;) {
    // Handle card readers
    handleReaders();

    // Handle door auto-lock timers
    handleDoorTimers();

    // Handle learning mode timeout
    handleLearningTimeout();

    // Yield to other tasks
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

// WiFi Task - runs on Core 0 (handles web server and OTA)
void wifiTask(void* parameter) {
  Serial.println("WiFi task started on Core 0");

  for (;;) {
    // Handle web server requests
    server.handleClient();

    // Handle OTA updates (only in Station mode)
    if (!isAPMode) {
      ArduinoOTA.handle();
    }

    // Faster response for web requests
    vTaskDelay(pdMS_TO_TICKS(1));
  }
}

// Log Flush Task - runs on Core 0 (low priority background operation)
void logFlushTask(void* parameter) {
  Serial.println("Log flush task started on Core 0");

  TickType_t lastFlush = xTaskGetTickCount();

  for (;;) {
    // Wait for flush interval or until queue has entries
    vTaskDelay(pdMS_TO_TICKS(100));

    // Check if it's time to flush
    TickType_t now = xTaskGetTickCount();
    int pendingCount = getPendingLogCount();

    bool shouldFlush = (pendingCount >= LOG_BUFFER_COUNT) ||
                       (pendingCount > 0 && (now - lastFlush) >= pdMS_TO_TICKS(LOG_FLUSH_INTERVAL));

    if (shouldFlush) {
      flushLogQueue();
      lastFlush = now;
    }
  }
}

// ============================================================================
// SETUP & LOOP
// ============================================================================
void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(1000);
  Serial.println("\n\n=== Card Reader System ===");
  Serial.printf("Firmware: %s\n", FIRMWARE_VERSION);

  // Initialize pins
  pinMode(STATUS_LED_PIN, OUTPUT);
  pinMode(DOOR1_PIN, OUTPUT);
  pinMode(DOOR2_PIN, OUTPUT);
  digitalWrite(STATUS_LED_PIN, LOW);

  // Load configuration FIRST (needed for door open state)
  loadDoorSettings();
  loadCards();

  // Start with doors locked (after settings loaded)
  digitalWrite(DOOR1_PIN, getDoor1Close());
  digitalWrite(DOOR2_PIN, getDoor2Close());

  // Initialize filesystem for logging
  if (!LittleFS.begin(true)) {
    Serial.println("LittleFS mount failed");
  } else {
    Serial.println("LittleFS mounted");
  }

  // Initialize hardware
  setupReaders();
  setupWiFi();
  setupWebServer();
  setupOTA();

  // Initialize NTP (after WiFi)
  setupNTP();

  // Initialize OLED display
  setupDisplay();

  // Create FreeRTOS synchronization primitives
  cardsMutex = xSemaphoreCreateMutex();
  doorStateMutex = xSemaphoreCreateMutex();
  learningMutex = xSemaphoreCreateMutex();

  if (cardsMutex == NULL || doorStateMutex == NULL || learningMutex == NULL) {
    Serial.println("ERROR: Failed to create mutexes!");
  }

  // Create log queue
  logQueue = xQueueCreate(LOG_QUEUE_SIZE, sizeof(LogEntry));
  if (logQueue == NULL) {
    Serial.println("ERROR: Failed to create log queue!");
  }

  // Create FreeRTOS tasks pinned to specific cores
  // Core 0: WiFi/Web (priority 1) + Log flush (priority 0)
  // Core 1: RFID readers + Door control (priority 2)

  BaseType_t result;

  result = xTaskCreatePinnedToCore(
    rfidTask,
    "RFID",
    RFID_TASK_STACK_SIZE,
    NULL,
    RFID_TASK_PRIORITY,
    &rfidTaskHandle,
    1  // Core 1
  );
  if (result != pdPASS) {
    Serial.println("ERROR: Failed to create RFID task!");
  }

  result = xTaskCreatePinnedToCore(
    wifiTask,
    "WiFi",
    WIFI_TASK_STACK_SIZE,
    NULL,
    WIFI_TASK_PRIORITY,
    &wifiTaskHandle,
    0  // Core 0
  );
  if (result != pdPASS) {
    Serial.println("ERROR: Failed to create WiFi task!");
  }

  result = xTaskCreatePinnedToCore(
    logFlushTask,
    "LogFlush",
    LOG_TASK_STACK_SIZE,
    NULL,
    LOG_TASK_PRIORITY,
    &logFlushTaskHandle,
    0  // Core 0
  );
  if (result != pdPASS) {
    Serial.println("ERROR: Failed to create Log flush task!");
  }

  result = xTaskCreatePinnedToCore(
    displayTask,
    "Display",
    DISPLAY_TASK_STACK_SIZE,
    NULL,
    DISPLAY_TASK_PRIORITY,
    &displayTaskHandle,
    0  // Core 0
  );
  if (result != pdPASS) {
    Serial.println("ERROR: Failed to create Display task!");
  }

  Serial.println("System ready! FreeRTOS tasks started.");
  Serial.printf("  - RFID task on Core 1 (priority %d)\n", RFID_TASK_PRIORITY);
  Serial.printf("  - WiFi task on Core 0 (priority %d)\n", WIFI_TASK_PRIORITY);
  Serial.printf("  - Log flush task on Core 0 (priority %d)\n", LOG_TASK_PRIORITY);
  Serial.printf("  - Display task on Core 0 (priority %d)\n", DISPLAY_TASK_PRIORITY);
}

void loop() {
  // All work is done in FreeRTOS tasks
  // This loop runs on Core 1 but we don't need it
  vTaskDelay(portMAX_DELAY);
}
