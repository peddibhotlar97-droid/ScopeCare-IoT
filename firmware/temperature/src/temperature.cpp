#include "temperature.h"
#include <cmath>

TemperatureResult evaluateTemperature(
    float temperature_c,
    bool sensor_read_ok,
    std::uint32_t sample_time_ms,
    float cooling_threshold_c
) {
    TemperatureResult result;
    result.sample_time_ms = sample_time_ms;

    if (!sensor_read_ok || !std::isfinite(temperature_c)) {
        return result;
    }

    result.temperature_c = temperature_c;
    result.temperature_valid = true;

    result.cooling_condition_met =
        std::isfinite(cooling_threshold_c) &&
        temperature_c <= cooling_threshold_c;

    return result;
}