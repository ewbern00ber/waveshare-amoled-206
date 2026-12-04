/*
 * Waveshare ESP32-S3-Touch-AMOLED-2.06
 *
 * Port in progress, see docs/PORT_STATUS.md for what has been tested on hardware.
 *
 * Pins and rails follow Waveshare's V1.0 schematic. The board was first brought up in
 * Launcher (bmorcelli/Launcher PR 435, by nevelate, MIT), which was used as a reference;
 * the structure follows boards/lilygo-t-watch-ultra, which has the same panel.
 */

#include "core/bus_HAL.h"
#include "core/powerSave.h"
#include "core/utils.h"
#include "hal/device.h"
#include "hal/inputs/buttons.h"
#include "hal/inputs/touch.h"
#include <Wire.h>
#include <XPowersLib.h>
#include <globals.h>
#include <interface.h>

#define WS_I2C_SDA 15
#define WS_I2C_SCL 14
#define WS_TOUCH_RST 9
#define WS_TOUCH_INT 38
#define WS_TOUCH_ADDR 0x38
#define WS_BOOT_BTN 0
// PWR key as seen by the ESP32: SYS_OUT is the drain of T1 (gate = PWRON), so the
// level is inverted -- LOW at rest, HIGH while the key is held.
#define WS_PWR_BTN 10
#define WS_SD_CS 17

static XPowersAXP2101 pmu;
static bool pmuReady = false;
static bool touchReady = false;

// Bruce draws into the canvas and never calls tft.display(), so this task pushes the
// framebuffer to the panel. The QSPI bus has no lock of its own: while the task runs it is
// also the one that writes the brightness and inversion registers.
#define WS_FRAME_GAP_MS 50
static TaskHandle_t flushTask = nullptr;
static volatile int pendingBrightness = -1;
static volatile int pendingInversion = -1;

static void writeBrightness(uint8_t brightval) {
    auto *panel = static_cast<Arduino_CO5300 *>(tft.outputDriver());
    if (panel) panel->setBrightness(brightval * 255 / 100);
}

static void taskFlush(void *) {
    int written = -1;
    int inverted = -1;
    for (;;) {
        // While the panel is dark only the brightness is kept up to date
        if (!isScreenOff && !isSleeping) tft.display();
        int wanted = pendingBrightness;
        if (wanted >= 0 && wanted != written) {
            writeBrightness(wanted);
            written = wanted;
        }
        int invert = pendingInversion;
        if (invert >= 0 && invert != inverted) {
            tft.invertDisplay(invert);
            inverted = invert;
        }
        vTaskDelay(pdMS_TO_TICKS(WS_FRAME_GAP_MS));
    }
}

static void touchReset(bool level) {
    pinMode(WS_TOUCH_RST, OUTPUT);
    digitalWrite(WS_TOUCH_RST, level);
}

static DeviceTouch touchCfg() {
    DeviceTouch cfg;
    // The reset goes through reset_cb instead of pin_rst so that it is pulsed once, at
    // init: with pin_rst set, hal_touch_read() would pulse it (190 ms) on every touch.
    cfg.reset_cb = touchReset;
    cfg.pin_irq = WS_TOUCH_INT;
    cfg.i2c_bus = &Wire;
    // Digitizer and panel share the native portrait orientation; undo the canvas rotation
    // rotation:              0      1      2      3
    const bool swapXY[4] = {false, true, false, true};
    const bool mirrorX[4] = {false, false, true, true};
    const bool mirrorY[4] = {false, true, true, false};
    for (int i = 0; i < 4; i++) {
        cfg.SwapXY[i] = swapXY[i];
        cfg.MirrorX[i] = mirrorX[i];
        cfg.MirrorY[i] = mirrorY[i];
    }
    return cfg;
}

static DeviceButtons buttonsCfg() { return DeviceButtons{WS_BOOT_BTN}; }

// SensorLib rejects FocalTech chip IDs it doesn't know; log them so that a failure on
// this board's FT3168 can be told apart from a wiring/power problem.
static void logTouchId(uint8_t reg) {
    Wire.beginTransmission(WS_TOUCH_ADDR);
    Wire.write(reg);
    if (Wire.endTransmission() != 0 || Wire.requestFrom(WS_TOUCH_ADDR, 1) != 1) {
        Serial.printf("[WS-206] touch reg 0x%02X: no answer\n", reg);
        return;
    }
    Serial.printf("[WS-206] touch reg 0x%02X = 0x%02X\n", reg, Wire.read());
}

/***************************************************************************************
** Function name: _setup_gpio()
** Description:   initial setup for the device
***************************************************************************************/
void _setup_gpio() {
    bruceConfigPins.sys_i2c = {(gpio_num_t)WS_I2C_SDA, (gpio_num_t)WS_I2C_SCL}; // sda, scl
    bruceConfigPins.i2c_bus = {(gpio_num_t)WS_I2C_SDA, (gpio_num_t)WS_I2C_SCL}; // sda, scl
    bruceConfigPins.SDCARD_bus = {
        (gpio_num_t)2, (gpio_num_t)3, (gpio_num_t)1, (gpio_num_t)WS_SD_CS
    }; // sck, miso, mosi, cs
    bruceConfigPins.uart_bus = {(gpio_num_t)44, (gpio_num_t)43}; // rx, tx (test pads)
    bruceConfigPins.gps_bus = {(gpio_num_t)44, (gpio_num_t)43};  // rx, tx (test pads)
    // No radio, NFC, IR or Ethernet on this board
    bruceConfigPins.rfTx = -1;
    bruceConfigPins.rfRx = -1;
    bruceConfigPins.irTx = -1;
    bruceConfigPins.irRx = -1;
    bruceConfigPins.CC1101_bus = {
        GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC
    };
    bruceConfigPins.NRF24_bus = {GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC};
    bruceConfigPins.PN532_bus = {
        GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC
    };
#if !defined(LITE_VERSION)
    bruceConfigPins.W5500_bus = {
        GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC
    };
    bruceConfigPins.LoRa_bus = {
        GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC
    };
#endif
    for (auto menu : {"RF", "NRF24", "IR", "LoRa", "Ethernet"}) bruceConfig.disabledMenus.push_back(menu);

    pinMode(TFT_CS, OUTPUT);
    digitalWrite(TFT_CS, HIGH);
    pinMode(WS_SD_CS, OUTPUT);
    digitalWrite(WS_SD_CS, HIGH);
    pinMode(WS_PWR_BTN, INPUT); // external pull-up R11

    setSysI2CBus(&Wire); // PMU, RTC and touch
#if defined(HAS_RTC)
    _rtc.setWire(getSysI2CBus());
#endif
    Wire.begin(WS_I2C_SDA, WS_I2C_SCL);

    // Only the rail the panel needs is touched: charger settings and the other rails keep
    // the PMU's own defaults. begin() turns off the TS (battery NTC) measurement.
    pmuReady = pmu.begin(Wire, AXP2101_SLAVE_ADDRESS, WS_I2C_SDA, WS_I2C_SCL);
    if (pmuReady) {
        pmu.setALDO2Voltage(3300); // pulls up DSI_PWR_EN, the panel's power enable
        pmu.enableALDO2();
        pmu.enableBattDetection();
        pmu.enableVbusVoltageMeasure();
        pmu.enableBattVoltageMeasure();
        pmu.enableSystemVoltageMeasure();
        delay(20);
    } else {
        Serial.println("[WS-206] AXP2101 not found");
    }

    hal_buttons_init(buttonsCfg(), 1);

    touchReady = hal_touch_init(touchCfg(), WS_TOUCH_ADDR);
    if (!touchReady) {
        Serial.println("[WS-206] Touch IC not started");
        logTouchId(0xA0); // device id (0x03 = FT3168)
        logTouchId(0xA3); // chip id
        logTouchId(0xA8); // vendor id
    }
}

/***************************************************************************************
** Function name: _pre_storage_gpio()
** Description:   shows the "Booting" text, drawn just before this call
***************************************************************************************/
void _pre_storage_gpio() { tft.display(); }

/***************************************************************************************
** Function name: _post_setup_gpio()
** Description:   starts pushing the canvas to the panel
***************************************************************************************/
void _post_setup_gpio() {
    if (xTaskCreate(taskFlush, "PanelFlush", 4096, NULL, 1, &flushTask) != pdPASS) {
        flushTask = nullptr;
        Serial.println("[WS-206] Panel flush task not started");
    }
}

/***************************************************************************************
** Function name: getBattery()
** Description:   Delivers the battery value from 0-100
***************************************************************************************/
int getBattery() {
    static int cached = 0;
    static unsigned long last = 0;
    if (!pmuReady) return 0;
    if (last != 0 && millis() - last < 5000) return cached;
    last = millis();

    inputLock(); // the input task polls touch on the same I2C bus
    int percent = pmu.isBatteryConnect() ? pmu.getBatteryPercent() : 0;
    inputUnlock();
    cached = constrain(percent, 0, 100);
    return cached;
}

/***************************************************************************************
** Function name: isCharging()
** Description:   Determines if the device is charging
***************************************************************************************/
bool isCharging() {
    if (!pmuReady) return false;
    inputLock();
    bool charging = pmu.isCharging();
    inputUnlock();
    return charging;
}

/*********************************************************************
** Function: setBrightness
** The AMOLED has no backlight; brightness is a CO5300 register.
**********************************************************************/
void _setBrightness(uint8_t brightval) {
    if (flushTask) pendingBrightness = brightval;
    else writeBrightness(brightval);
}

/*********************************************************************
** Function: _invertDisplay
** Same as the brightness: goes through the flush task once it runs
**********************************************************************/
void _invertDisplay(bool invert) {
    if (flushTask) pendingInversion = invert;
    else tft.invertDisplay(invert);
}

/*********************************************************************
** Function: InputHandler
** Handles the variables PrevPress, NextPress, SelPress, AnyKeyPress and EscPress
**********************************************************************/
void InputHandler(void) {
    static unsigned long tm = 0;
    // PWR may still be held from powering on: arm it only once seen released
    static bool pwrWasDown = true;
    bool pwrDown = digitalRead(WS_PWR_BTN) == HIGH;
    bool pwrPressed = pwrDown && !pwrWasDown;
    pwrWasDown = pwrDown;

    if (pwrPressed && millis() - tm > 200) {
        tm = millis();
        if (!wakeUpScreen()) {
            AnyKeyPress = true;
            EscPress = true;
        }
        return;
    }

    if (touchReady && (millis() - tm > 200 || LongPress)) {
        BruceTouchPoint t;
        if (hal_touch_read(touchCfg(), t)) {
            tm = millis();
            if (!hal_touch_apply(t)) return;
        }
    }
    hal_buttons_poll_1(buttonsCfg());
}

/*********************************************************************
** Function: powerOff
** PMU shutdown; hold PWR to turn the watch back on
**********************************************************************/
void powerOff() {
    if (pmuReady) pmu.shutdown();

    esp_sleep_enable_ext0_wakeup((gpio_num_t)WS_BOOT_BTN, LOW);
    delay(200);
    esp_deep_sleep_start();
}
