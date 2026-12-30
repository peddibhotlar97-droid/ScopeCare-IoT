# Windows verification results

Completed on 30 December 2026 using scripts/verify.ps1 -IncludeHeltecBuild.

- Temperature evaluation: 9 cases passed, zero failures.
- Simulated sensor checks: 16 checks passed, zero failures.
- Heltec compilation: passed.
- Program storage: 294979 bytes (8%).
- Global variables: 21564 bytes (6%).

Tools: MSYS2 GCC 16.2.0, Arduino CLI 1.6.0, Heltec core 3.3.8,
DallasTemperature 4.0.6 and OneWire 2.3.8.

Actual command output and exit codes:
[test evidence](test_evidence/windows/20261230T094028Z/)

These tests ran on the Windows laptop. Physical sensor verification,
calibration, current measurements and approval of the cooling criterion
remain pending.
