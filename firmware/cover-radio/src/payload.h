#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

// Same field names/order as docs/sample-data and dashboard/schema.py.
enum class State : std::uint8_t {
    InUse = 0, Cooling = 1, ReadyToCover = 2,
    Reminder = 3, Stored = 4, Fault = 5
};

struct UplinkData {
    float temperature_c = 0.0f;
    bool temperature_valid = false;
    bool cover_present = false;
    bool cover_valid = false;
    State state = State::Fault;
    std::uint16_t reminder_delay_s = 180;
};

// 10 bytes: state, temp x100 (int16), flags, delay (uint16), reserved x4
std::array<std::uint8_t, 10> encodeUplink(const UplinkData& data);
bool decodeUplink(const std::uint8_t* bytes, std::size_t length, UplinkData& out);

// Downlink: {0x01, delay_hi, delay_lo}, delay 30-3600 s.
bool decodeDownlink(const std::uint8_t* bytes, std::size_t length,
                    std::uint16_t& reminder_delay_s);
