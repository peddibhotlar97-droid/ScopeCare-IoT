# Simulated tests

Laptop tests with fixed values, no hardware:
- `test_cover.cpp`: cover absent, switch bounce, cover present, fake GPIO6 level.
- `test_payload.cpp`: encode/decode round trip, invalid temperature,
  downlink 240 s accepted, 0 / 3601 / wrong command rejected.

These test the logic only. Magnet alignment, real wiring and TTN radio
behaviour still need lab verification.
