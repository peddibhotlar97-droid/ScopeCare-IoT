# Temperature sensor circuit

![DS18B20 circuit](ds18b20_wiring.png)

[PDF](ds18b20_wiring.pdf) · [KiCad schematic](ds18b20_wiring.kicad_sch)

DS18B20 VDD connects to 3V3 (J3.3), DQ to GPIO4 (J3.15), and GND to GND (J3.1).
R1 is a 4.7 kΩ pull-up between DQ and 3V3. Firmware uses `DATA_PIN = 4`.
Confirm the probe leads from the supplier documentation before wiring.
Physical verification is pending.

Open `ds18b20_wiring.kicad_pro` in KiCad. Keep the symbol library and `sym-lib-table` alongside it.
The custom symbols show only the relevant Heltec pins and named probe terminals.
KiCad 10.0.8 electrical-rule check: 0 errors, 0 warnings.

## References

[1] Heltec Automation, “WiFi LoRa 32 V3.2,” sec. 2.2, p. 9. [Online]. Available: https://resource.heltec.cn/download/WiFi_LoRa_32_V3/HTIT-WB32LA_V3.2.pdf. Accessed: Dec. 30, 2026.

[2] Analog Devices, “DS18B20 Programmable Resolution 1-Wire Digital Thermometer,” rev. 6, Fig. 7, p. 7, Jul. 2019. [Online]. Available: https://www.analog.com/media/en/technical-documentation/data-sheets/ds18b20.pdf. Accessed: Dec. 30, 2026.
