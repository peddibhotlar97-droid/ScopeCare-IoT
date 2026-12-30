#pragma once

#include <cstdint>

struct CoverResult {
    bool cover_present = false;
    bool cover_valid = false;
    std::uint32_t sample_time_ms = 0;
};

// pin_high=true means reed contact open (magnet away).
// A change is accepted only after it stays stable for debounce_ms.
class CoverDebouncer {
public:
    explicit CoverDebouncer(std::uint32_t debounce_ms = 50);

    CoverResult update(bool pin_high, std::uint32_t now_ms);
    CoverResult latest() const;

private:
    std::uint32_t debounce_ms_;
    bool candidate_present_ = false;
    std::uint32_t candidate_since_ms_ = 0;
    bool started_ = false;
    CoverResult latest_;
};
