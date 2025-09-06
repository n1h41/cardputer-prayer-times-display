#pragma once
#include <Arduino.h>

struct SalahTimes {
  String Fajr;
  String Dhuhr;
  String Asr;
  String Maghrib;
  String Isha;
};

String convertTo12HourFormat(const String &time24);
