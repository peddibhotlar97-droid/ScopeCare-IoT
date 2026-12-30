#include "payload.h"
#include <cmath>

std::array<std::uint8_t, 10> encodeUplink(const UplinkData& data) {
    std::array<std::uint8_t, 10> b{};
    b[0] = static_cast<std::uint8_t>(data.state);
    const std::int16_t temp = data.temperature_valid
        ? static_cast<std::int16_t>(std::lround(data.temperature_c * 100.0f)) : 0;
    b[1] = static_cast<std::uint8_t>(temp >> 8);
    b[2] = static_cast<std::uint8_t>(temp & 0xFF);
    b[3] = (data.temperature_valid ? 1 : 0)
         | (data.cover_present ? 2 : 0)
         | (data.cover_valid ? 4 : 0);
    b[4] = static_cast<std::uint8_t>(data.reminder_delay_s >> 8);
    b[5] = static_cast<std::uint8_t>(data.reminder_delay_s & 0xFF);
    return b;
}

bool decodeUplink(const std::uint8_t* bytes, std::size_t length, UplinkData& out) {
    if (bytes == nullptr || length != 10 || bytes[0] > 5) return false;
    out.state = static_cast<State>(bytes[0]);
    const std::int16_t temp = static_cast<std::int16_t>((bytes[1] << 8) | bytes[2]);
    out.temperature_c = temp / 100.0f;
    out.temperature_valid = bytes[3] & 1;
    out.cover_present = bytes[3] & 2;
    out.cover_valid = bytes[3] & 4;
    out.reminder_delay_s = static_cast<std::uint16_t>((bytes[4] << 8) | bytes[5]);
    return out.reminder_delay_s >= 30 && out.reminder_delay_s <= 3600;
}

bool decodeDownlink(const std::uint8_t* bytes, std::size_t length,
                    std::uint16_t& reminder_delay_s) {
    if (bytes == nullptr || length != 3 || bytes[0] != 0x01) return false;
    const std::uint16_t delay =
        static_cast<std::uint16_t>((bytes[1] << 8) | bytes[2]);
    if (delay < 30 || delay > 3600) return false;
    reminder_delay_s = delay;
    return true;
}
