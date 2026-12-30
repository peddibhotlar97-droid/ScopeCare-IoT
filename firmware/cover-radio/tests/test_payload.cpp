#include <cassert>
#include <cmath>
#include <iostream>
#include "../src/payload.h"

int main() {
    UplinkData in;
    in.temperature_c = 27.0f; in.temperature_valid = true;
    in.cover_present = false; in.cover_valid = true;
    in.state = State::ReadyToCover; in.reminder_delay_s = 180;
    auto bytes = encodeUplink(in);
    UplinkData out;
    assert(decodeUplink(bytes.data(), bytes.size(), out));
    assert(std::fabs(out.temperature_c - 27.0f) < 0.01f);
    assert(out.temperature_valid && !out.cover_present && out.cover_valid);
    assert(out.state == State::ReadyToCover && out.reminder_delay_s == 180);

    in.temperature_valid = false; in.state = State::Fault;
    bytes = encodeUplink(in);
    assert(decodeUplink(bytes.data(), bytes.size(), out));
    assert(!out.temperature_valid && out.state == State::Fault);

    std::uint16_t delay = 0;
    const std::uint8_t good[] = {0x01, 0x00, 0xF0};   // 240 s, as sample-data
    assert(decodeDownlink(good, 3, delay) && delay == 240);
    const std::uint8_t zero[] = {0x01, 0x00, 0x00};
    const std::uint8_t big[] = {0x01, 0x0E, 0x11};    // 3601 s
    const std::uint8_t bad[] = {0x09, 0x00, 0xF0};
    assert(!decodeDownlink(zero, 3, delay));
    assert(!decodeDownlink(big, 3, delay));
    assert(!decodeDownlink(bad, 3, delay));

    std::cout << "payload tests passed\n";
}
