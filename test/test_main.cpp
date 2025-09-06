#include "../src/utils.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <unity.h>

// --- Test convertTo12HourFormat ---
void test_convertTo12HourFormat() {
  TEST_ASSERT_EQUAL_STRING("12:00 AM", convertTo12HourFormat("00:00").c_str());
  TEST_ASSERT_EQUAL_STRING("01:15 AM", convertTo12HourFormat("01:15").c_str());
  TEST_ASSERT_EQUAL_STRING("12:30 PM", convertTo12HourFormat("12:30").c_str());
  TEST_ASSERT_EQUAL_STRING("03:45 PM", convertTo12HourFormat("15:45").c_str());
  TEST_ASSERT_EQUAL_STRING("11:59 PM", convertTo12HourFormat("23:59").c_str());
}

// --- Test SalahTimes parsing (mocked) ---
void test_parseSalahTimes() {
  // Simulate a JSON payload from AlAdhan API
  String payload =
      R"({"data":{"timings":{"Fajr":"04:30","Dhuhr":"12:15","Asr":"15:45","Maghrib":"18:30","Isha":"20:00"}}})";
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, payload);
  TEST_ASSERT_FALSE(error);

  SalahTimes times;
  JsonObject timings = doc["data"]["timings"];
  times.Fajr = convertTo12HourFormat(timings["Fajr"].as<String>());
  times.Dhuhr = convertTo12HourFormat(timings["Dhuhr"].as<String>());
  times.Asr = convertTo12HourFormat(timings["Asr"].as<String>());
  times.Maghrib = convertTo12HourFormat(timings["Maghrib"].as<String>());
  times.Isha = convertTo12HourFormat(timings["Isha"].as<String>());

  TEST_ASSERT_EQUAL_STRING("04:30 AM", times.Fajr.c_str());
  TEST_ASSERT_EQUAL_STRING("12:15 PM", times.Dhuhr.c_str());
  TEST_ASSERT_EQUAL_STRING("03:45 PM", times.Asr.c_str());
  TEST_ASSERT_EQUAL_STRING("06:30 PM", times.Maghrib.c_str());
  TEST_ASSERT_EQUAL_STRING("08:00 PM", times.Isha.c_str());
}

// --- Test location parsing (mocked) ---
void test_parseLocation() {
  String payload =
      R"({"lat":24.7136,"lon":46.6753,"city":"Riyadh","country":"Saudi Arabia"})";
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, payload);
  TEST_ASSERT_FALSE(error);

  float lat = doc["lat"].as<float>();
  float lon = doc["lon"].as<float>();
  String city = doc["city"].as<String>();
  String country = doc["country"].as<String>();

  TEST_ASSERT_FLOAT_WITHIN(0.0001, 24.7136, lat);
  TEST_ASSERT_FLOAT_WITHIN(0.0001, 46.6753, lon);
  TEST_ASSERT_EQUAL_STRING("Riyadh", city.c_str());
  TEST_ASSERT_EQUAL_STRING("Saudi Arabia", country.c_str());
}

// --- Test error handling for bad JSON ---
void test_badJsonParsing() {
  String payload = R"({bad json)";
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, payload);
  TEST_ASSERT_TRUE(error);
}

void setup() {
  UNITY_BEGIN();
  RUN_TEST(test_convertTo12HourFormat);
  RUN_TEST(test_parseSalahTimes);
  RUN_TEST(test_parseLocation);
  RUN_TEST(test_badJsonParsing);
  UNITY_END();
}

void loop() {
  // not used
}
