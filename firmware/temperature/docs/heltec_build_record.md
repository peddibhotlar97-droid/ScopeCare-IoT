# Reported Heltec build

## Evidence source

The following output was pasted by Neha from her Windows PowerShell session during development. This is a transcribed user-provided record, not a raw build log captured in the assistant's environment. Arduino CLI is not installed in the environment used for the saved Linux test rerun.

Target: Heltec WiFi LoRa 32 V3, PCB revision V3.2. Core: `Heltec-esp32:esp32` 3.3.8. Libraries reported by `arduino-cli lib list`: DallasTemperature 4.0.6 and OneWire 2.3.8. Arduino CLI: 1.6.0.

## Command and reported output

```text
arduino-cli compile --fqbn Heltec-esp32:esp32:heltec_wifi_lora_32_V3 --build-path ".\build\heltec" "."
Sketch uses 294979 bytes (8%) of program storage space. Maximum is 3342336 bytes.
Global variables use 21564 bytes (6%) of dynamic memory, leaving 306116 bytes for local variables. Maximum is 327680 bytes.
```

This was the build reported after the rediscovery change. No device upload or physical run is claimed. A previous build before that change reported a slightly smaller program size.

## Fresh raw evidence

Run `scripts/verify.ps1 -IncludeHeltecBuild` through PowerShell as described in the module README. It creates a new dated Windows evidence folder containing tool versions, exit codes and raw output. That fresh log is stronger evidence than this transcribed record.
