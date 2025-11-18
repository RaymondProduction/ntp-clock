# ESP32-C3 NTP Clock with SSD1306 OLED

This project displays real time fetched from an NTP server on an SSD1306 OLED screen using an ESP32-C3 Super Mini.  
Time is synchronized automatically via Wi-Fi and shown in Kyiv timezone.

![schema](schema.png)

## Requirements

- ESP32-C3 Super Mini
- SSD1306 OLED (128x64, I2C)
- Arduino IDE with:
  - ESP32 board support
  - Adafruit GFX Library
  - Adafruit SSD1306 Library

## Wiring (ESP32-C3 → OLED)

| OLED Pin | ESP32-C3 GPIO |
|----------|---------------|
| SDA      | GPIO 8        |
| SCL      | GPIO 9        |
| VCC      | 3.3V / 5V     |
| GND      | GND           |

I2C initialization used in the sketch:
```cpp
Wire.begin(8, 9);
```

## Wi-Fi and NTP

Update Wi-Fi credentials:
```cpp
const char* WIFI_SSID     = "WIFI_2";
const char* WIFI_PASSWORD = "qwerty12345";
```

NTP server:
```cpp
const char* ntpServer = "pool.ntp.org";
```

Timezone: Kyiv (UTC+2, DST +1h)

## Display Output

- Header: "NTP Clock (Kyiv)"
- Current time (HH:MM:SS)
- Current date (YYYY-MM-DD)
- Status messages during Wi-Fi and NTP synchronization

## How to Run

1. Install required libraries in Arduino IDE.
2. Flash the sketch to ESP32-C3.
3. Open Serial Monitor at 115200 baud.
4. After Wi-Fi and NTP sync, the clock updates every second.

## Example Display

```
 NTP Clock (Kyiv)
      14:35:42

      2025-11-17
```
