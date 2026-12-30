#pragma once

#include <Arduino.h>
#include "cover.h"

class ReedSensor {
public:
    void begin();
    void update();
    CoverResult latest() const;

private:
    static constexpr int REED_PIN = 6;  // MC-38A, other lead to GND
    CoverDebouncer debouncer_;
};
