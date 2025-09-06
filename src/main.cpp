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

bool fetchLocation(float &lat, float &lon, String &city) {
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
      http.end();
      return true;
    }
  }

  http.end();
  return false;
}

void setup() {
  M5Cardputer.begin();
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
    String city = "";

    if (fetchLocation(latitude, longitude, city)) {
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

void loop() {
  M5Cardputer.update();
  if (millis() - lastUpdate > updateInterval) {
    lastUpdate = millis();
    M5Cardputer.Display.setCursor(10, 110);
    struct tm timeinfo;
    if (getLocalTime(&timeinfo)) {
      char buf[64];
      strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
      M5Cardputer.Display.print("Time: ");
      M5Cardputer.Display.print(buf);
    } else {
      M5Cardputer.Display.print("Failed to get time");
    }
  }
}
