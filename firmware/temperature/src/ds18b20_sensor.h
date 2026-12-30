#pragma once

#include <OneWire.h>
#include <DallasTemperature.h>
#include "temperature.h"

class DS18B20Sensor {
public:
    explicit DS18B20Sensor(float cooling_threshold_c);

    void begin();
    void update();
    TemperatureResult latest() const;

private:
    static constexpr int DATA_PIN = 4;
    static constexpr std::uint32_t SAMPLE_INTERVAL_MS = 2000;
    static constexpr std::uint32_t CONVERSION_WAIT_MS = 750;

    OneWire wire_;
    DallasTemperature sensor_;

    float cooling_threshold_c_;
    TemperatureResult latest_result_;

    bool conversion_pending_ = false;
    std::uint32_t conversion_started_ms_ = 0;
};
