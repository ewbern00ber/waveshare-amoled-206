# Third-party code and attribution

This firmware is a stripped-down copy of **Bruce** (<https://github.com/BruceDevices/firmware>,
AGPL-3.0-or-later), cut down to a single board: the Waveshare ESP32-S3-Touch-AMOLED-2.06.
The whole project stays under the **GNU Affero General Public License v3.0 or later**;
see [`LICENSE`](LICENSE).

> This file documents attribution for copyleft compliance. It is not legal
> advice; if you redistribute this firmware, review these obligations yourself.

## Bruce

- Upstream: <https://github.com/BruceDevices/firmware>, base commit `2b6ba4d4`.
- License: AGPL-3.0-or-later.
- Copyright (C) the Bruce authors and contributors (pr3y, bmorcelli, IncursioHack and
  many others; see the upstream repository's history and contributor list).
- Almost all source code in this repository is theirs. The sub-GHz, IR, NFC/RFID, NRF24,
  LoRa, FM, GPS and Ethernet modules were removed because the watch has no such hardware,
  and with them the Flipper Zero, Momentum, rc-switch, ProtoPirate and ST RFAL-derived code
  that Bruce's own `THIRD_PARTY.md` lists. None of that code is shipped here.

## Board support references

- **Launcher** PR 435 by nevelate (<https://github.com/bmorcelli/Launcher>, MIT): pin and
  power reference for this watch.
- **Waveshare** ESP32-S3-Touch-AMOLED-2.06 examples and schematic (Apache-2.0): panel
  geometry and initialisation.

## Bundled libraries (linked dependencies)

Fetched via PlatformIO `lib_deps` (see `platformio.ini`) and linked into the
firmware. Each library keeps its own license; the URL is the exact source Bruce
builds against. Consult each upstream repository for the authoritative license
text and copyright holders — the SPDX identifiers below are provided as a guide.

### Bruce/community forks (adjusted to build in Bruce)

Several dependencies are **forks** maintained for the project: they carry
patches for the pioarduino ESP32 core, memory reductions, API changes or
bug-fixes that upstream has not merged. They remain the work of their original
authors under the original license; only the fork host differs.

- **Adafruit BusIO** — fork <https://github.com/emericklaw/Adafruit-BusIO_Bruce>
  (`1.17.2-bruce.1`) of <https://github.com/adafruit/Adafruit_BusIO> (MIT).
- **mquickjs** — <https://github.com/BruceDevices/mquickjs>, the JS interpreter
  built on Fabrice Bellard's QuickJS / quickjs-ng (MIT). Powers the Bruce
  JavaScript interpreter.
- **WireGuard-ESP32-Arduino** — <https://github.com/sayacom/WireGuard-ESP32-Arduino>
  (`feature/esp-netif` branch), an Arduino port of Jason A. Donenfeld's WireGuard
  (the embedded crypto is derived from the reference implementation).
- **OneWire** — fork <https://github.com/bmorcelli/OneWire> (`patch-1`) of
  Paul Stoffregen's OneWire (MIT-style).
- **ESP32-PsRamFS** — fork <https://github.com/bmorcelli/ESP32-PsRamFS>
  (`patch-1`) of <https://github.com/tobozo/ESP32-PsRamFS> (MIT).
- **SimpleCLI** — <https://github.com/rennancockles/SimpleCLI> fork of
  <https://github.com/spacehuhntech/SimpleCLI> (MIT).

### Upstream libraries (unmodified, from the PlatformIO registry)

- **Time** — `paulstoffregen/Time` (LGPL-2.1) —
  <https://github.com/PaulStoffregen/Time>
- **LibSSH-ESP32** — ESP32 port of libssh (LGPL-2.1) —
  <https://github.com/ewpa/LibSSH-ESP32>
- **NTPClient** (`3.2.1`, MIT) — <https://github.com/arduino-libraries/NTPClient>
- **ESP32Time** (`2.0.6`, MIT) — <https://github.com/fbiego/ESP32Time>
- **ArduinoJson** (MIT) — <https://github.com/bblanchon/ArduinoJson>
- **ESP8266Audio** & **ESP8266SAM** (`earlephilhower`, LGPL-2.1 / mixed) —
  <https://github.com/earlephilhower/ESP8266Audio>,
  <https://github.com/earlephilhower/ESP8266SAM>
- **FFT** (`tinyu-zhao/FFT`) — <https://github.com/tinyu-zhao/FFT>
- **NimBLE-Arduino** (`h2zero`, `2.5`, Apache-2.0) —
  <https://github.com/h2zero/NimBLE-Arduino>
- **JPEGDecoder** (`Bodmer`) — <https://github.com/Bodmer/JPEGDecoder>
- **AnimatedGIF** (`bitbank2`, Apache-2.0) —
  <https://github.com/bitbank2/AnimatedGIF>
- **PNGdec** (`bitbank2`, `1.1.2`, Apache-2.0) —
  <https://github.com/bitbank2/PNGdec>
- **AsyncTCP** & **ESPAsyncWebServer** (`ESP32Async`, LGPL-3.0) —
  <https://github.com/ESP32Async/AsyncTCP>,
  <https://github.com/ESP32Async/ESPAsyncWebServer>
- **FastLED** (`3.10.3`, MIT) — <https://github.com/FastLED/FastLED>

## Vendored libraries (`lib/`)

Libraries checked into the tree under `lib/` (PlatformIO private libraries).
Some are Bruce-authored HAL glue; others are copied third-party code, sometimes
trimmed or adapted. Each retains its original author's license.

- **`lib/TFT_eSPI`** — Bodmer's TFT_eSPI (`2.5.43`), FreeBSD/MIT/BSD; itself
  derived from Adafruit_ILI9341 (MIT) and Adafruit_GFX (BSD). See
  `lib/TFT_eSPI/license.txt`. Upstream: <https://github.com/Bodmer/TFT_eSPI>.
- **`lib/TFT_eSPI_QRcode`** — Domenico Silletti's QR renderer for TFT_eSPI —
  <https://github.com/dsilletti/TFT_eSPI_QRcode>. Bundles a compact QR encoder
  (`src/qrencode.c` / `qrbits.h`) of the widely-copied lightweight `qrencode`
  lineage (Reed-Solomon ECC + frame masking).
- **`lib/Bad_Usb_Lib`** — BadUSB HID stack assembled from several sources, each
  keeping its own header:
  - `USBHIDKeyboard.*`, `USBHIDMouse.*`, `KeyboardLayout*` — Arduino LLC /
    Peter Barrett (LGPL-2.1); layouts derived from the Arduino Keyboard library.
  - `USBHID.*` — Espressif Systems (Apache-2.0), from the Arduino-ESP32 TinyUSB
    HID driver.
  - `BleKeyboard.*` — BLE HID keyboard/mouse (NimBLE port, in the lineage of
    T-vK's ESP32-BLE-Keyboard).
  - `CH9329_Keyboard.*` — CH9329 UART-HID bridge support.
- **`lib/HAL`** — Bruce's own hardware-abstraction layer
  (<https://github.com/pr3y/Bruce>). Wraps display backends (LovyanGFX, M5GFX,
  TFT_eSPI) and bundles:
  - `io_expander/Adafruit_AW9523.*` — Adafruit AW9523 GPIO expander driver (BSD),
    from <https://github.com/adafruit/Adafruit_AW9523>; plus a `PCA9555` driver.
  - `sd_card/*` — SD / SD_MMC / `sd_diskio` adapted from the Arduino-ESP32 SD
    library (Espressif / Arduino LLC, LGPL-2.1).
- **`lib/utility`** — M5Stack support code: `AXP192.*` (AXP192 PMIC),
  `bq27220.*` (TI BQ27220 fuel gauge) and `Keyboard.*` (M5Cardputer keyboard
  matrix by "Forairaaaaa"), from M5Stack's board libraries (MIT).
- **`lib/RTC`** — `cplus_RTC` (M5Stack Core/StickC BM8563) and `pcf85063_RTC`
  (NXP PCF85063) real-time-clock drivers.
- **`lib/CYD-touch`** — resistive/capacitive touch for Cheap-Yellow-Display
  boards; pin definitions from rzeldent's
  `platformio-espressif32-sunton` board support.
- **`lib/mquickjs_headers`** — headers generated from the **mquickjs** fork
  above (see `gen_mqjs_headers.py`).
- **`lib/DisplayDrivers`** — bmorcelli's display driver collection
  (<https://github.com/bmorcelli/DisplayDrivers>, MIT AND GPL-3.0-or-later), including the
  Arduino_GFX-derived CO5300 QSPI driver used for the AMOLED panel.
- **`lib/SensorLib`** — Lewis He's sensor drivers (<https://github.com/lewisxhe/SensorLib>,
  MIT), used for the FT3168 touch controller. The datasheets, examples and the Bosch
  BHI260/BHI360 firmware blobs (`src/bosch/firmware`, `src/BoschFirmware.h`) are left out of
  this copy because nothing here uses them.
- **`lib/XPowersLib`** — Lewis He's power-management drivers
  (<https://github.com/lewisxhe/XPowersLib>, MIT), used for the AXP2101. Datasheets,
  examples and the MicroPython port are left out.
- **`lib/ESP32_Button`** — Espressif's button component
  (<https://github.com/esp-arduino-libs/ESP32_Button>, Apache-2.0).
- **`lib/Adafruit-BusIO`** — vendored copy of the Adafruit BusIO fork listed above.
- **`lib/BruceWifite`** — WirelessPi WiFite port; see `lib/BruceWifite/UPSTREAM.md` for its
  sources and retained licenses.
- **`lib/RotaryEncoder`** — Matthias Hertel's RotaryEncoder
  (<https://github.com/mathertel/RotaryEncoder>, BSD).
