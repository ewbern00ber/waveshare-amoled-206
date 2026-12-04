# Port status — Waveshare ESP32-S3-Touch-AMOLED-2.06

**Running on the watch, see TEST_LOG.md.** Base: BruceDevices/firmware `2b6ba4d4`, stripped to this board. Env: `waveshare-s3-amoled-206`.

| Stage | State |
|---|---|
| Compiles | yes (2026-12-04; firmware.bin 3,226,208 of 4,653,056 bytes) |
| Boots | yes, to the main menu (2026-12-03) |
| Touch | detected; menu scrolling and selection by touch verified by the owner (2026-12-03) |
| Renders | yes; colours, position and rounded-corner layout confirmed by the owner (2026-12-03) |
| Wi-Fi | scan works (owner, 2026-12-04) |
| Keys / battery / charging / sleep | not tested |

Build: `pio run -e waveshare-s3-amoled-206`, with `PLATFORMIO_CORE_DIR` set to a dedicated folder.

## Integration decision

1. **Reuse Bruce's DisplayDrivers (chosen).** It already drives a CO5300 410x502 over QSPI
   for `lilygo-t-watch-ultra`, so the port is one board folder.
2. A new graphics backend or CO5300 shim: rejected, it would duplicate existing code.

The T-Watch Ultra's landscape panel definition is not copied: this port uses Waveshare's
portrait geometry and lets the canvas own rotation.

## Open risks

- SensorLib's FT6X36 driver rejects chip IDs it does not list and FT3168 is not listed by
  name. Launcher uses the same driver on this watch. On failure the boot log prints the IDs.
- The panel window offset differs from Launcher's; a shifted or wrapped image means this.
- GPIO10 polarity comes from the schematic and contradicts Launcher.
- Battery NTC measurement is off (XPowersLib default). Charger settings are not changed.
  Watch charging temperature and stop if anything runs hot.
- Holding PWR for several seconds is a hardware power-off in the AXP2101.
- Upstream PR 3074 (Waveshare 1.75C, same display controller) is open; check it before a PR.

## First-device checklist (done up to Wi-Fi)

1. Boot factory firmware; check display, touch, keys, charging. Photograph the board.
2. Obtain and verify the factory recovery image and the BOOT-mode procedure.
3. Confirm the chip: `esptool flash-id` (expect 32 MB) and 8 MB octal PSRAM.
4. Flash the merged image at 0x0, with the serial monitor open.
5. In order: boot log, PSRAM size, AXP2101 found, display, colours/offset, touch corners,
   BOOT, PWR, settings, Wi-Fi scan on your own network, battery, charging, sleep/wake.

Credits: pin reference from Launcher PR 435 by nevelate (MIT); geometry from Waveshare's
examples (Apache-2.0). Developed with AI assistance.
