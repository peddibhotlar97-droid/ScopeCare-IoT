# Run laptop tests from firmware/cover-radio in PowerShell.
g++ -std=c++17 -Wall -Wextra -I tests/fakes src/cover.cpp src/reed_sensor.cpp tests/test_cover.cpp -o test_cover.exe
.\test_cover.exe
g++ -std=c++17 -Wall -Wextra src/payload.cpp tests/test_payload.cpp -o test_payload.exe
.\test_payload.exe
