# Hardware notes — Waveshare ESP32-S3-Touch-AMOLED-2.06

Source: Waveshare schematic V1.0 unless noted. Nothing here has been measured on a real
watch; compare the board revision when it arrives.

| Item | Value |
|---|---|
| MCU | ESP32-S3R8, 8 MB in-package **octal** PSRAM |
| Flash | GD25Q256 (32 MB, quad). Factory firmware is built for 16 MB |
| Display | CO5300 QSPI 410x502: CS 12, SCK 11, D0-D3 4/5/6/7, RST 8, TE 13; column offset 22 |
| Display supply | VCC3V3 (DCDC1); `DSI_PWR_EN` is pulled up to **ALDO2** |
| Touch | FT3168 @ 0x38: RST 9, INT 38 |
| I2C | SDA 15, SCL 14: touch, AXP2101 (0x34), PCF85063 RTC (0x51), QMI8658 (0x6B), ES8311, ES7210 |
| BOOT key | GPIO0, active low |
| PWR key | AXP2101 PWRON; GPIO10 (`SYS_OUT`) sees it through a MOSFET, so **active high** |
| microSD | SCK 2, MISO 3, MOSI 1, CS 17 |
| Audio (unused) | MCLK 16, BCLK 41, LRCK 45, DOUT 40, DIN 42, amp enable 46; supply ALDO1 |
| Motor (unused) | GPIO18, supply ALDO3 |
| RTC INT / IMU INT1 | 39 / 21 |
| Battery NTC | `TS` goes to a part labelled "Thermistor 10K". XPowersLib disables the TS measurement in `begin()` (Waveshare's and Launcher's code inherit this) |

## Where the references disagree

| Topic | Launcher PR 435 | Waveshare | Used here |
|---|---|---|---|
| PSRAM | `qio_qspi` | octal (schematic + factory sdkconfig) | `qio_opi` |
| GPIO10 | active low | active high by schematic | active high |
| Panel | 502x410, row offset 22 | 410x502, column offset 22 | Waveshare's |
