$ErrorActionPreference = "Stop"
$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$root = Split-Path -Parent $scriptDir

g++ -std=c++17 -Wall -Wextra -I"$root/tests/fakes" -I"$root/src" "$root/src/ldr_sensor.cpp" "$root/tests/test_ldr.cpp" -o "$root/test_ldr.exe"
& "$root/test_ldr.exe"

g++ -std=c++17 -Wall -Wextra -I"$root/tests/fakes" -I"$root/src" "$root/src/status_leds.cpp" "$root/src/state_machine.cpp" "$root/tests/test_state_machine.cpp" -o "$root/test_sm.exe"
& "$root/test_sm.exe"
