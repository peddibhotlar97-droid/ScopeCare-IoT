#pragma once
#include <cstdint>
#include "scopecare_types.h"
#include "status_leds.h"

class ScopeCareStateMachine {
public:
  scopecare::OperatingState evaluate(
      bool microscopeOn,
      bool tempValid,
      bool coolingReady,
      bool coverPresent,
      bool coverValid,
      uint16_t reminderDelaySec,
      uint32_t nowMs);

  void updateLeds(scopecare::OperatingState state, uint32_t nowMs) const;
  static const char* stateName(scopecare::OperatingState state);
  void resetTimer();

private:
  bool reminderRunning_ = false;
  uint32_t reminderStartMs_ = 0;
};
