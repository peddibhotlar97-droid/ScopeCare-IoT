# Cover and radio module

**Owner:** Rahul. **Repository folder:** `firmware/cover-radio/` (TTN formatters in `ttn/`).

MC-38A reed switch on GPIO6 (other lead to GND, input pull-up).
Returns `cover_present`, `cover_valid` and sample time for Vishal's state machine.
Payload fields match `docs/sample-data/` and `dashboard/schema.py`.

## Files
- `src/cover.h/.cpp` - debounce logic, tested on laptop
- `src/reed_sensor.h/.cpp` - GPIO6 reading
- `src/payload.h/.cpp` - uplink encode/decode, downlink delay check (30-3600 s)
- `cover_radio.ino` - standalone example, prints cover status
- `tests/` - laptop tests with fixed values and a fake Arduino header
- `docs/integration.md` - calls/fields for Vishal and Girish

## Tests
```text
g++ -std=c++17 -Wall -Wextra -I tests/fakes src/cover.cpp src/reed_sensor.cpp tests/test_cover.cpp -o test_cover
g++ -std=c++17 -Wall -Wextra src/payload.cpp tests/test_payload.cpp -o test_payload
```
Both passed. Real wiring, magnet position, TTN join and gateway tests are lab work.
