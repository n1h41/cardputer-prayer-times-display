#include "Arduino.h"
#include "ArduinoJson.h"
#include "ArduinoJson/Deserialization/DeserializationError.hpp"
#include "ArduinoJson/Document/JsonDocument.hpp"
#include "ArduinoJson/Json/JsonDeserializer.hpp"
#include "M5Cardputer.h"
#include "WString.h"
#include "WiFiType.h"
#include "esp32-hal.h"
#include <HTTPClient.h>
#include <WiFi.h>
#include <ctime>

const char *ssid = "Zain-B520-3E53";
const char *password = "fwtc2244";

const char *ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 3 * 3600; // Example: GMT+3
const int dayLightOffset_sec = 0;

unsigned long lastUpdate = 0;
const signed long updateInterval = 1000;

struct SalahTimes {
  String Fajr;
  String Dhuhr;
  String Asr;
  String Maghrib;
  String Isha;
};

String convertTo12HourFormat(const String &time24) {
  int hour = time24.substring(0, 2).toInt();
  int minute = time24.substring(3, 5).toInt();
  String period = "AM";

  if (hour >= 12) {
    period = "PM";
    if (hour > 12)
      hour -= 12;
  } else if (hour == 0) {
    hour = 12;
  }

  char buffer[6];
  snprintf(buffer, sizeof(buffer), "%02d:%02d", hour, minute);
  return String(buffer) + " " + period;
}

bool fetchSalahTimes(String date, String city, String country,
                     SalahTimes &times) {

  country.replace(" ", "+");
  city.replace(" ", "+");
  HTTPClient http;
  String url = "http://api.aladhan.com/v1/timingsByCity/" + date +
               "?city=" + city + "&country=" + country +
               "&method=4&adjustment=1";
  http.begin(url);
  int httpCode = http.GET();

  if (httpCode == HTTP_CODE_OK) {
    String payload = http.getString();
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, payload);
    if (!error) {
      JsonObject timings = doc["data"]["timings"];
      times.Fajr = convertTo12HourFormat(timings["Fajr"].as<String>());
      times.Dhuhr = convertTo12HourFormat(timings["Dhuhr"].as<String>());
      times.Asr = convertTo12HourFormat(timings["Asr"].as<String>());
      times.Maghrib = convertTo12HourFormat(timings["Maghrib"].as<String>());
      times.Isha = convertTo12HourFormat(timings["Isha"].as<String>());

      http.end();
      return true;
    }
  }
  http.end();
  return false;
}

bool fetchLocation(float &lat, float &lon, String &city, String &country) {
  HTTPClient http;
  http.begin("http://ip-api.com/json");
  int httpCode = http.GET();

  if (httpCode == HTTP_CODE_OK) {
    String payload = http.getString();
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, payload);
    if (!error) {
      lat = doc["lat"].as<float>();
      lon = doc["lon"].as<float>();
      city = doc["city"].as<String>();
      country = doc["country"].as<String>();
      http.end();
      return true;
    }
  }

  http.end();
  return false;
}

void setup() {
  Serial.begin(115200);

  auto cfg = M5.config();

  M5Cardputer.begin(cfg, true);
  M5Cardputer.Display.setTextSize(1.1);
  M5Cardputer.Display.setCursor(10, 10);
  M5Cardputer.Display.print("Connecting to WiFi ...");

  WiFi.begin(ssid, password);

  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 20) {
    delay(500);
    M5Cardputer.update();
    tries++;
  }

  M5Cardputer.Display.clearDisplay();
  M5Cardputer.Display.setCursor(10, 10);
  if (WiFi.status() == WL_CONNECTED) {
    M5Cardputer.Display.print("WiFi connected!");
    M5Cardputer.Display.setCursor(10, 30);
    M5Cardputer.Display.print("IP: ");
    M5Cardputer.Display.print(WiFi.localIP());

    // Sync time
    configTime(gmtOffset_sec, dayLightOffset_sec, ntpServer);
    struct tm timeinfo;
    int ntpTries = 0;
    while (!getLocalTime(&timeinfo) && ntpTries < 10) {
      delay(500);
      ntpTries++;
    }

    float latitude = 0.0, longitude = 0.0;
    String city = "", country = "";

    if (fetchLocation(latitude, longitude, city, country)) {
      M5Cardputer.Display.setCursor(10, 50);
      M5Cardputer.Display.print("Location: " + city);
      M5Cardputer.Display.setCursor(10, 70);
      M5Cardputer.Display.print("Lat: " + String(latitude, 4));
      M5Cardputer.Display.setCursor(10, 90);
      M5Cardputer.Display.print("Lon: " + String(longitude, 4));
    } else {
      M5Cardputer.Display.setCursor(10, 50);
      M5Cardputer.Display.print("Location fetch failed!");
    }

  } else {
    M5Cardputer.Display.print("WiFi failed!: ");
    M5Cardputer.Display.print(WiFi.status());
  }
}

void showSalahTimes(const String &city, const String &country,
                    const SalahTimes &times) {
  M5Cardputer.Display.clearDisplay();
  M5Cardputer.Display.setCursor(10, 10);
  M5Cardputer.Display.print("Salah Times for " + city + ", " + country);
  M5Cardputer.Display.setCursor(10, 30);
  M5Cardputer.Display.print("Fajr: " + times.Fajr);
  M5Cardputer.Display.setCursor(10, 50);
  M5Cardputer.Display.print("Dhuhr: " + times.Dhuhr);
  M5Cardputer.Display.setCursor(10, 70);
  M5Cardputer.Display.print("Asr: " + times.Asr);
  M5Cardputer.Display.setCursor(10, 90);
  M5Cardputer.Display.print("Maghrib: " + times.Maghrib);
  M5Cardputer.Display.setCursor(10, 110);
  M5Cardputer.Display.print("Isha: " + times.Isha);
}

void loop() {
  M5Cardputer.update();
  struct tm timeinfo;
  getLocalTime(&timeinfo);

  if (M5Cardputer.Keyboard.isChange()) {
    if (M5Cardputer.Keyboard.isPressed()) {
      if (M5Cardputer.Keyboard.isKeyPressed('r') ||
          M5Cardputer.Keyboard.isKeyPressed('R')) {
        M5Cardputer.Display.clearDisplay();
        M5Cardputer.Display.setCursor(10, 10);
        M5Cardputer.Display.print("Fetching Salah Times...");

        float latitude = 0.0, longitude = 0.0;
        String city = "", country = "";
        String date = String(timeinfo.tm_mday) + "-" +
                      String(timeinfo.tm_mon + 1) + "-" +
                      String(timeinfo.tm_year + 1900);

        if (fetchLocation(latitude, longitude, city, country)) {
          SalahTimes times;
          if (fetchSalahTimes(date, city, country, times)) {
            showSalahTimes(city, country, times);
          } else {
            M5Cardputer.Display.clearDisplay();
            M5Cardputer.Display.setCursor(10, 30);
            M5Cardputer.Display.print("Failed to fetch Salah times");
          }
        } else {
          M5Cardputer.Display.clearDisplay();
          M5Cardputer.Display.setCursor(10, 10);
          M5Cardputer.Display.print("Failed to fetch location");
        }
      }
    }
  }
}
