#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "time.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ⚙️ Wi-Fi settings
const char* WIFI_SSID     = "WIFI_2";
const char* WIFI_PASSWORD = "qwerty12345";

// ⚙️ NTP settings
const char* ntpServer = "pool.ntp.org";
// Kyiv: UTC+2, +1 hour for daylight saving time (can be changed if needed)
const long gmtOffset_sec     = 2 * 3600;
const int  daylightOffset_sec = 3600;

int lastSecond = -1;

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to WiFi");
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Connecting WiFi...");
  display.display();

  int retries = 0;
  while (WiFi.status() != WL_CONNECTED && retries < 50) {
    delay(200);
    Serial.print(".");
    retries++;
  }
  Serial.println();

  display.clearDisplay();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi connected");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());

    display.setCursor(0, 0);
    display.println("WiFi OK");
    display.setCursor(0, 10);
    display.println(WiFi.localIP().toString());
  } else {
    Serial.println("WiFi FAILED");
    display.setCursor(0, 0);
    display.println("WiFi FAILED");
  }
  display.display();
  delay(1000);
}

void setupTime() {
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  Serial.println("Getting time from NTP...");

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Sync NTP...");
  display.display();

  struct tm timeinfo;
  int retries = 0;
  while (!getLocalTime(&timeinfo) && retries < 20) {
    Serial.println("Failed to obtain time, retry...");
    delay(500);
    retries++;
  }

  display.clearDisplay();
  if (retries < 20) {
    Serial.println("Time synchronized");
    display.setCursor(0, 0);
    display.println("NTP OK");
  } else {
    Serial.println("NTP FAILED");
    display.setCursor(0, 0);
    display.println("NTP FAILED");
  }
  display.display();
  delay(1000);
}

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32-C3 NTP Clock");

  // I2C for ESP32-C3 Super Mini: SDA = 8, SCL = 9
  Wire.begin(8, 9);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for (;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Booting clock...");
  display.display();

  connectWiFi();
  setupTime();
}

void loop() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    // If temporarily no time available — show error
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("No time data");
    display.display();
    delay(1000);
    return;
  }

  int hours   = timeinfo.tm_hour;
  int minutes = timeinfo.tm_min;
  int seconds = timeinfo.tm_sec;

  if (seconds != lastSecond) {
    lastSecond = seconds;

    // Format time string HH:MM:SS
    char timeStr[9];
    snprintf(timeStr, sizeof(timeStr), "%02d:%02d:%02d", hours, minutes, seconds);

    // Format date string YYYY-MM-DD
    char dateStr[11];
    snprintf(dateStr, sizeof(dateStr), "%04d-%02d-%02d",
             timeinfo.tm_year + 1900,
             timeinfo.tm_mon + 1,
             timeinfo.tm_mday);

    display.clearDisplay();

    // Header
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("NTP Clock (Kyiv)");

    // Large time display
    display.setTextSize(2);
    int16_t x1, y1;
    uint16_t w, h;
    display.getTextBounds(timeStr, 0, 0, &x1, &y1, &w, &h);
    int x = (SCREEN_WIDTH - w) / 2;
    int y = 18;
    display.setCursor(x, y);
    display.println(timeStr);

    // Date at bottom
    display.setTextSize(1);
    display.setCursor(18, 48);
    display.println(dateStr);

    display.display();

    // Debug output to serial
    Serial.print("Time: ");
    Serial.print(timeStr);
    Serial.print("  Date: ");
    Serial.println(dateStr);
  }

  delay(10);
}
