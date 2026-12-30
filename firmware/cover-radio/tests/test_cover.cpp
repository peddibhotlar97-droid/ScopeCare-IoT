#include <cassert>
#include <iostream>
#include "../src/cover.h"
#include "../src/reed_sensor.h"

int main() {
    CoverDebouncer cover(50);
    assert(!cover.update(true, 0).cover_valid);      // not stable yet
    CoverResult r = cover.update(true, 60);          // pin HIGH = cover absent
    assert(r.cover_valid && !r.cover_present);
    cover.update(false, 100);                        // magnet arrives
    cover.update(true, 110);                         // bounce
    r = cover.update(false, 120);
    assert(!r.cover_present);                        // still not stable
    r = cover.update(false, 175);                    // stable LOW = cover present
    assert(r.cover_valid && r.cover_present);

    ReedSensor sensor;
    sensor.begin();
    fakePinLevel() = LOW; fakeMillis() = 1000; sensor.update();
    fakeMillis() = 1060; sensor.update();
    assert(sensor.latest().cover_present);

    std::cout << "cover tests passed\n";
}
