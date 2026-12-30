#include "ds18b20_sensor.h"
#include <Arduino.h>
#include <cmath>

DS18B20Sensor::DS18B20Sensor(float cooling_threshold_c)
    : wire_(DATA_PIN),
      sensor_(&wire_),
      cooling_threshold_c_(cooling_threshold_c) {
}

void DS18B20Sensor::begin() {
    latest_result_ = TemperatureResult{};

    sensor_.begin();
    sensor_.setResolution(12);
    sensor_.setWaitForConversion(false);

    sensor_.requestTemperatures();
    conversion_started_ms_ = millis();
    conversion_pending_ = true;
}

void DS18B20Sensor::update() {
    const std::uint32_t now = millis();
    const std::uint32_t elapsed = now - conversion_started_ms_;

    if (conversion_pending_ && elapsed >= CONVERSION_WAIT_MS) {
        const bool conversion_complete = sensor_.isConversionComplete();
        const float reading = sensor_.getTempCByIndex(0);

        const bool reading_ok =
            conversion_complete &&
            std::isfinite(reading) &&
            reading != DEVICE_DISCONNECTED_C &&
            reading >= -55.0f &&
            reading <= 125.0f;

        latest_result_ = evaluateTemperature(
            reading,
            reading_ok,
            now,
            cooling_threshold_c_
        );

        conversion_pending_ = false;

        if (!reading_ok) {
            // Rediscover the sensor after disconnection or startup absence.
            sensor_.begin();
            sensor_.setResolution(12);
            sensor_.setWaitForConversion(false);
        }
    }

    if (!conversion_pending_ && elapsed >= SAMPLE_INTERVAL_MS) {
        sensor_.requestTemperatures();
        conversion_started_ms_ = millis();
        conversion_pending_ = true;
    }
}

TemperatureResult DS18B20Sensor::latest() const {
    TemperatureResult result = latest_result_;

    if (millis() - result.sample_time_ms > 5000U) {
        result.temperature_valid = false;
        result.cooling_condition_met = false;
    }

    return result;
}
