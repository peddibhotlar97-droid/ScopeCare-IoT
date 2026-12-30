#pragma once
#include "Arduino.h"
#include "OneWire.h"

constexpr float DEVICE_DISCONNECTED_C = -127.0f;

class DallasTemperature {
public:
    explicit DallasTemperature(OneWire*) {}

    void begin() {
        discovered_ = Fake::connected;
    }

    void setResolution(int) {}

    void setWaitForConversion(bool enabled) {
        Fake::waits_for_conversion = enabled;
    }

    void requestTemperatures() {
        ++Fake::requests;
    }

    bool isConversionComplete() {
        return Fake::conversion_complete;
    }

    float getTempCByIndex(unsigned) {
        return discovered_ && Fake::connected
            ? Fake::reading
            : DEVICE_DISCONNECTED_C;
    }

private:
    bool discovered_ = false;
};
