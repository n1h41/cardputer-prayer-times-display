#include "utils.h"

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
