#pragma once

#include <cstdint>

struct TemperatureResult {
    float temperature_c = 0.0f;
    bool temperature_valid = false;
    bool cooling_condition_met = false;
    std::uint32_t sample_time_ms = 0;
};

TemperatureResult evaluateTemperature(
    float temperature_c,
    bool sensor_read_ok,
    std::uint32_t sample_time_ms,
    float cooling_threshold_c
);