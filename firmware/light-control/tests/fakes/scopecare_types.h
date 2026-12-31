#pragma once
#include <cstdint>

namespace scopecare {

enum class OperatingState : uint8_t {
  InUse = 0,
  Cooling = 1,
  ReadyToCover = 2,
  Reminder = 3,
  Stored = 4,
  Fault = 5,
  Unknown = 255
};

} // namespace scopecare
