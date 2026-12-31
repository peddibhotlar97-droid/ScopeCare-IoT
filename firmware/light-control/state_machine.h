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
      uint32_t nowMs) {

    // Invalid sensor data must never indicate ready
    if (!tempValid || !coverValid) {
      reminderRunning_ = false;
      return scopecare::OperatingState::Fault;
    }

    if (microscopeOn) {
      reminderRunning_ = false;
      return scopecare::OperatingState::InUse;
    }

    if (!coolingReady) {
      reminderRunning_ = false;
      return scopecare::OperatingState::Cooling;
    }

    if (coverPresent) {
      reminderRunning_ = false;
      return scopecare::OperatingState::Stored;
    }

    // Microscope OFF, cooled, and cover absent
    if (!reminderRunning_) {
      reminderStartMs_ = nowMs;
      reminderRunning_ = true;
    }

    const uint32_t delayMs = static_cast<uint32_t>(reminderDelaySec) * 1000UL;
    if ((nowMs - reminderStartMs_) >= delayMs) {
      return scopecare::OperatingState::Reminder;
    }
    return scopecare::OperatingState::ReadyToCover;
  }

  void updateLeds(scopecare::OperatingState state, uint32_t nowMs) const {
    switch (state) {
      case scopecare::OperatingState::Cooling:
        yellowOn();
        break;
      case scopecare::OperatingState::ReadyToCover:
        greenOn();
        break;
      case scopecare::OperatingState::Reminder:
        redOn();
        break;
      case scopecare::OperatingState::Fault:
      case scopecare::OperatingState::Unknown:
        if ((nowMs / 500U) % 2U == 0U) redOn();
        else allLedsOff();
        break;
      case scopecare::OperatingState::InUse:
      case scopecare::OperatingState::Stored:
      default:
        allLedsOff();
        break;
    }
  }

  static const char* stateName(scopecare::OperatingState state) {
    switch (state) {
      case scopecare::OperatingState::InUse:        return "IN_USE";
      case scopecare::OperatingState::Cooling:      return "COOLING";
      case scopecare::OperatingState::ReadyToCover: return "READY_TO_COVER";
      case scopecare::OperatingState::Reminder:     return "REMINDER";
      case scopecare::OperatingState::Stored:       return "STORED";
      case scopecare::OperatingState::Fault:        return "FAULT";
      default:                                      return "UNKNOWN";
    }
  }

private:
  bool reminderRunning_ = false;
  uint32_t reminderStartMs_ = 0;
};
