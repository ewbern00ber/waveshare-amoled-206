# Test log

Sessions on the watch, oldest first. Copy this block for each session.

```text
Date:
Watch board revision / SKU:
Bruce upstream commit:
Our branch / commit:
Framework and PlatformIO versions:
Build command and result:
Flash method, port, offsets:
Factory firmware backed up / recovery tested? :
What was expected:
What actually happened:
Serial output / crash details:
Photo/video/screenshot link:
Next smallest experiment:
```

## 2026-12-03 — first boot

- Commit 878866f8, merged image written at 0x0 with esptool 5.3.0, hash verified. Factory
  flash backed up first; restore not tested.
- Chip: ESP32-S3 rev v0.2, 32 MB flash (c8 4019).
- Boots to the main menu (`first-mainMenu` at 9.6 s); no resets in a 30 s log.
- PSRAM: 8 MB found. The 412 KB canvas was allocated.
- Touch: driver initialised, reports FT6336U (chip id 0x64).
- AXP2101: no "not found" message; values not checked.
- LittleFS mount failed once (factory data at that address), then boot continued.
- microSD not mounted (no information on whether a card was inserted).
- Open: `i2cWrite ESP_ERR_INVALID_STATE` then a failed touch read at 13.6 s and 27.1 s.
- Open: `__pinMode(): Invalid IO 255` at 106 ms.
- After `--after no-reset`, RTS resets stayed in the bootloader; `--after watchdog-reset` started the app.
- Not yet observed: picture, touch coordinates, keys, Wi-Fi, battery, charging.

### Result: black screen

- Observed by the owner: screen stays black while the boot log reaches the main menu.
- Found in the source: with `USE_CANVAS` drawing only reaches the framebuffer, and nothing in
  Bruce calls `tft.display()`. `lilygo-t-watch-ultra` has the same setup (not tested here).
- Change, untested on hardware: board-local flush task. It also owns the brightness writes,
  as the QSPI bus has no lock.
- Also changed: `TFT_IPS` 0 -> 1; with `colorInverted` defaulting to 1, 0 gave inverted colours.
- Not ruled out until it lights up: panel supply (ALDO2 was not read back), window offset.

### Flush build flashed

- App only at 0x10000 (sha256 639b2c08...), hash verified, watchdog reset.
- Reaches the main menu at 10.5 s; no resets in a 40 s log. Flush task reported no error.
- I2C touch read errors still present (13.6 s, 33.4 s).
- Picture: yes (owner). Colours, position and touch not yet confirmed.

### Owner's photo: green background, icon right of centre

- Icon/label about 46 px right: menu coordinates were computed from 502, before the screen
  size was known. They are now recalculated on the first draw.
- Owner: black at startup, then wrong colours; froze when changing the UI colour setting.
- Correction: the `TFT_IPS` change above had no effect, the CO5300 driver ignores it.
  Reverted; `DEFAULT_COLOR_INVERTED=0` instead. Stored value on the watch is 0.
- Likely, not proven: the inversion write collided with the flush task on the bus (freeze,
  maybe the odd colours). Inversion now goes through the flush task.

- Owner: still green with `colorInverted` 0, so inversion is not the cause.
- Found in the source: `sdcardSPI` and the display bus both used SPI2; mounting the SD card
  resets SPI2 and sets full-duplex mode, just after "Booting" is drawn. The photo's colours fit
  data line D2 stuck high (black -> 0x4444), which commands (one line) would not notice.
- Change, untested on hardware: display moved to SPI3.

### SPI3 build flashed

- App only at 0x10000 (sha256 0d093422...), hash verified. Reaches the main menu at 9.1 s; no
  resets in a 40 s log. One I2C touch read error (13.6 s); IO 255 message still present.
- Colours and icon position: awaiting the owner's observation.
- Owner's photo: black background, purple UI, icon and label centred. Colours and position fixed.
  Remaining: rounded corners cut off PREV/NEXT, the clock's left edge and the battery icon.

### Rounded-corner layout flashed

- App only at 0x10000 (sha256 235e6c67...), hash verified. Main menu at 9.8 s; no resets in a
  35 s log. Touch read errors at 13.7 s and 27.2 s, as before.
- `SCREEN_CORNER_RADIUS=110` (estimated from a photo), footer 8 px taller. Awaiting photos.
- Owner's photo: frame follows the glass, all items visible; clock, battery and NEXT touch the
  frame curve. Insets now measured from the frame line (+3 px) instead of the glass edge.

### Adjusted corner layout flashed

- App only at 0x10000 (sha256 e12027a7...), hash verified. Main menu at 8.8 s; no resets in a
  30 s log. Touch read errors at 13.7 s and 27.2 s, as before. Awaiting a photo.
- Owner's photo: clock, battery, PREV/SEL/NEXT clear of the rounded frame; owner approves the layout.
- Owner: touchscreen navigation works on the watch (menu scrolling and selection, responsive).
  Occasional I2C touch read errors in the log are still open.

### Stripped build flashed (2026-12-04)

- Project `waveshare-amoled-206`: other boards and the RF, IR, NFC/RFID, NRF24, LoRa, FM, GPS
  and Ethernet modules removed. firmware.bin 3,226,208 bytes (was 4,180,496). Bootloader and
  partition table byte-identical to the previous build, so flashed app only at 0x10000
  (sha256 55e2989a...), hash verified.
- Boots to the main menu. Internal heap free at the main menu 162 KB (was 141 KB), largest block
  86 KB (was 65 KB). Touch read error at 13.7 s and the missing-theme message, as before.
- Owner: touch, menus, Wi-Fi scan work; the removed menus are gone; boot time fine, maybe faster.
