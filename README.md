# Bruce for the Waveshare ESP32-S3-Touch-AMOLED-2.06

A stripped-down build of [Bruce](https://github.com/BruceDevices/firmware) for one device:
the Waveshare ESP32-S3-Touch-AMOLED-2.06 watch.

![Bruce main menu on the Waveshare ESP32-S3 Touch AMOLED 2.06](docs/images/waveshare-amoled-206.jpg)

*Running on the watch, with working touchscreen navigation and a layout adapted to the
rounded screen.*

## What is different from Bruce

- **One board.** Only the `waveshare-s3-amoled-206` environment is kept. Every other board,
  the CI, Docker files and PCB designs are removed.
- **Only the hardware the watch has.** The sub-GHz, IR, NFC/RFID, NRF24, LoRa, FM radio,
  GPS and Ethernet modules are removed; the watch has none of these. Their JavaScript
  functions remain as stubs that throw "not available on this device", so existing scripts
  fail cleanly instead of crashing.
- **Kept:** Wi-Fi tools, BLE tools, BadUSB, the JavaScript interpreter, the file manager,
  the web UI, the clock, themes and the settings menus.
- **Board-specific fixes:**
  - The CO5300 QSPI panel runs on SPI3, so the SD card (SPI2) no longer resets it.
  - A flush task owns the shared QSPI bus. Brightness and colour inversion go through it,
    so changing them no longer freezes the watch.
  - Menus, the status bar and footers are inset to clear the rounded screen corners.

## Status

| Item | State |
|---|---|
| Boots to the main menu | yes |
| Display: colours, position, rounded-corner layout | verified on the watch |
| Touch: scrolling and selection | verified on the watch |
| Wi-Fi, battery, charging, sleep, PWR/BOOT keys | not yet tested |

Details are in [docs/PORT_STATUS.md](docs/PORT_STATUS.md), [docs/TEST_LOG.md](docs/TEST_LOG.md)
and [docs/HARDWARE_NOTES.md](docs/HARDWARE_NOTES.md).

## Building

You need [PlatformIO](https://platformio.org/).

```sh
pio run -e waveshare-s3-amoled-206
```

This produces two images:

| File | Write at | Contains |
|---|---|---|
| `Bruce-waveshare-s3-amoled-206.bin` (project root) | `0x0` | bootloader, partition table and app |
| `.pio/build/waveshare-s3-amoled-206/firmware.bin` | `0x10000` | app only |

## Installing

> **Experimental firmware.** It has been tested on one watch only. Battery, charging, sleep
> and the PWR/BOOT keys have not been tested yet. Back up your watch before flashing, and
> stop if it gets hot or charging looks wrong.

You need [esptool](https://github.com/espressif/esptool) (`pip install esptool`) and a USB-C
data cable. The watch appears as a USB-Serial/JTAG port: `COMx` on Windows, `/dev/ttyACM0`
on Linux. Replace `PORT` below with yours.

1. **Identify the watch.** This does not write anything.

   ```sh
   esptool --chip esp32s3 --port PORT flash-id
   ```

   Continue only if it reports an ESP32-S3, 8 MB embedded PSRAM and 32 MB flash. Note the MAC.

2. **Back up the whole flash.** On this watch, plain `esptool read-flash` can stall partway
   through, so use the included script. It retries failing blocks in smaller pieces and
   checks the result against the chip.

   ```sh
   python tools/backup_flash.py PORT <MAC from step 1> watch-full.bin
   ```

   The result must be exactly 33,554,432 bytes and end with `VERIFIED`. Keep it somewhere safe.

3. **First install** (replaces the factory firmware):

   ```sh
   esptool --chip esp32s3 --port PORT write-flash 0x0 Bruce-waveshare-s3-amoled-206.bin
   ```

   No erase is needed. On first boot the firmware may format its file-system area.

4. **Updates** (keeps your settings and files):

   ```sh
   esptool --chip esp32s3 --port PORT --after watchdog-reset write-flash 0x10000 firmware.bin
   ```

### Recovery

- **Restore your backup:**

  ```sh
  esptool --chip esp32s3 --port PORT write-flash 0x0 watch-full.bin
  ```

- **Factory firmware:** Waveshare publishes the stock image for this board on its wiki. Their
  instructions erase the flash first (`esptool --chip esp32s3 --port PORT erase-flash`), then
  write the image at `0x0`.
- **If the port does not appear:** unplug USB, power the watch off (hold PWR), hold BOOT,
  plug USB in, then release BOOT. This is the standard ESP32-S3 download mode; it has not
  been needed on this watch yet.

## Credits

This project is based on [Bruce](https://github.com/BruceDevices/firmware) by BruceDevices
(commit `2b6ba4d4`) and retains its core functionality. The Waveshare-specific hardware
support, rounded-screen layout adaptations, and reduced feature set are modifications made
for this edition. Full credit for the original firmware belongs to the Bruce developers and
contributors.

For problems specific to this Waveshare build, please open an issue in this repository. For
issues affecting the original Bruce firmware, refer to the upstream project.

- Pin and power reference: [Launcher](https://github.com/bmorcelli/Launcher) PR 435 by
  nevelate (MIT).
- Panel geometry and initialisation: Waveshare's examples and schematic for this board
  (Apache-2.0).
- Display, touch and power drivers: bmorcelli's DisplayDrivers, and Lewis He's SensorLib and
  XPowersLib.

Every library and its license is listed in [THIRD_PARTY.md](THIRD_PARTY.md).

## License

GNU Affero General Public License v3.0 or later, as in Bruce. See [LICENSE](LICENSE).
