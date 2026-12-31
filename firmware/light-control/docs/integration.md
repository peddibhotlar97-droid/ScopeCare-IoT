# Integration Interface (Vishal)

## Inputs Required

| Source | Field | Meaning |
| :--- | :--- | :--- |
| Neha (`DS18B20Sensor`) | `temperature_valid` | `true` when reading is fresh and valid |
| Neha (`DS18B20Sensor`) | `cooling_condition_met` | `true` when safe-cover temperature is reached |
| Rahul (`ReedSwitchDebouncer`) | `cover_present` | `true` when magnet/cover is detected |
| Rahul (`ReedSwitchDebouncer`) | `cover_valid` | `true` after initial debounce settles |
| Downlink / Default | `reminder_delay_s` | Configurable delay in seconds (default: `180`) |

## Outputs Provided

- `microscopeOn` (`bool`): Derived from filtered GPIO 5 LDR reading with hysteresis.
- `OperatingState`: `IN_USE`, `COOLING`, `READY_TO_COVER`, `REMINDER`, `STORED`, or `FAULT`.
- Local LED indications on GPIOs 7 (Yellow), 47 (Green), and 48 (Red).
