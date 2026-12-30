# Temperature sensor circuit

![DS18B20 circuit diagram](ds18b20_wiring.png)

[View PDF](ds18b20_wiring.pdf)

| Heltec connection | DS18B20 terminal |
| --- | --- |
| 3V3 - J3.3 | VDD |
| GPIO4 - J3.15 | DQ |
| GND - J3.1 | GND |

R1: 4.7 kOhm pull-up resistor between DQ and 3V3.
Firmware: `DATA_PIN = 4`.

Confirm the probe leads using the supplier documentation before wiring.
Physical verification is pending.

## References

[1] Heltec Automation, "WiFi LoRa 32 V3.2," sec. 2.2, p. 9. [Online]. Available: https://resource.heltec.cn/download/WiFi_LoRa_32_V3/HTIT-WB32LA_V3.2.pdf. Accessed: Dec. 30, 2026.

[2] Analog Devices, "DS18B20 Programmable Resolution 1-Wire Digital Thermometer," rev. 6, Fig. 7, p. 7, Jul. 2019. [Online]. Available: https://www.analog.com/media/en/technical-documentation/data-sheets/ds18b20.pdf. Accessed: Dec. 30, 2026.
