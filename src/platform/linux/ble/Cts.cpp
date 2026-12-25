#include "platform/linux/ble/Cts.h"

#include <ctime>

namespace awtrix::ble::cts {

bool parse(const Bytes& value, LocalTime& out) {
  if (value.size() < 9) return false;
  LocalTime t;
  t.year = value[0] | value[1] << 8;
  t.month = value[2];
  t.day = value[3];
  t.hour = value[4];
  t.minute = value[5];
  t.second = value[6];
  t.millisecond = value[8] * 1000 / 256;
  if (t.year < 2020 || t.year > 2099 || t.month < 1 || t.month > 12 || t.day < 1 || t.day > 31 || t.hour > 23 ||
      t.minute > 59 || t.second > 59)
    return false;
  out = t;
  return true;
}

long long unixMs(const LocalTime& time) {
  std::tm local{};
  local.tm_year = time.year - 1900;
  local.tm_mon = time.month - 1;
  local.tm_mday = time.day;
  local.tm_hour = time.hour;
  local.tm_min = time.minute;
  local.tm_sec = time.second;
  local.tm_isdst = -1;
  const std::time_t at = std::mktime(&local);
  return at < 0 ? -1 : static_cast<long long>(at) * 1000 + time.millisecond;
}

}
