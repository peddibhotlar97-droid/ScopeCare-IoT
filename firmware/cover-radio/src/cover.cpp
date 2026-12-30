#include "cover.h"

CoverDebouncer::CoverDebouncer(std::uint32_t debounce_ms)
    : debounce_ms_(debounce_ms) {}

CoverResult CoverDebouncer::update(bool pin_high, std::uint32_t now_ms) {
    const bool present = !pin_high;  // magnet near = pin LOW

    if (!started_ || present != candidate_present_) {
        started_ = true;
        candidate_present_ = present;
        candidate_since_ms_ = now_ms;
    }

    if (now_ms - candidate_since_ms_ >= debounce_ms_) {
        latest_.cover_present = candidate_present_;
        latest_.cover_valid = true;
        latest_.sample_time_ms = now_ms;
    }
    return latest_;
}

CoverResult CoverDebouncer::latest() const {
    return latest_;
}
