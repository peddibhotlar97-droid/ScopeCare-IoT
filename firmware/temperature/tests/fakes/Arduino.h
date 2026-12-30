#pragma once
#include <cstdint>

namespace Fake {
    inline std::uint32_t now = 0;
    inline bool connected = true;
    inline bool conversion_complete = true;
    inline float reading = 25.0f;
    inline unsigned requests = 0;
    inline bool waits_for_conversion = true;

    inline void reset() {
        now = 0;
        connected = true;
        conversion_complete = true;
        reading = 25.0f;
        requests = 0;
        waits_for_conversion = true;
    }
}

inline std::uint32_t millis() {
    return Fake::now;
}
