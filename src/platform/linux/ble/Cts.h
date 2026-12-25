#pragma once

#include <cstdint>

#include "platform/linux/ble/BleTypes.h"

// The Bluetooth SIG Current Time Service, which an iPhone offers to the devices paired with it.
namespace awtrix::ble::cts {

constexpr const char* kService = "1805";
constexpr const char* kCurrentTime = "2a2b";

// Local time of the device that reports it; the service names no time zone here.
struct LocalTime {
  int year = 0, month = 0, day = 0, hour = 0, minute = 0, second = 0, millisecond = 0;
};

// year (little-endian), month, day, hours, minutes, seconds, day of week, 1/256 s, reason. A phone
// that does not know its date sends zeros, which are refused.
bool parse(const Bytes& value, LocalTime& out);

// Unix time in milliseconds of that local time in the process's time zone, or -1.
long long unixMs(const LocalTime& time);

}
