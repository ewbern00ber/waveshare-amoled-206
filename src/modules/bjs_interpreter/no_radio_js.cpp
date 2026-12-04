// The Waveshare AMOLED 2.06 has no IR, Sub-GHz, RFID or NRF24 hardware. The script API
// keeps these entries (its function table is pre-generated), and each one reports that.
#if !defined(LITE_VERSION) && !defined(DISABLE_INTERPRETER)
#include "ir_js.h"
#include "subghz_js.h"
#include "rfid_js.h"
#include "nrf24_js.h"

static JSValue notAvailable(JSContext *ctx, const char *what) {
    return JS_ThrowTypeError(ctx, "%s is not available on this device", what);
}

extern "C" {
JSValue native_irRead(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "IR"); }
JSValue native_irReadRaw(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "IR"); }
JSValue native_irTransmit(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "IR"); }
JSValue native_irTransmitFile(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "IR"); }
JSValue native_subghzProtoDecode(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "SubGHz"); }
JSValue native_subghzProtoEncode(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "SubGHz"); }
JSValue native_subghzProtoInfo(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "SubGHz"); }
JSValue native_subghzProtoTransmit(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "SubGHz"); }
JSValue native_subghzRead(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "SubGHz"); }
JSValue native_subghzReadRaw(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "SubGHz"); }
JSValue native_subghzSetFrequency(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "SubGHz"); }
JSValue native_subghzTransmit(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "SubGHz"); }
JSValue native_subghzTransmitFile(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "SubGHz"); }
JSValue native_subghzTxEnd(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "SubGHz"); }
JSValue native_subghzTxPulses(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "SubGHz"); }
JSValue native_subghzTxSetup(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "SubGHz"); }
JSValue native_rfidClear(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "RFID"); }
JSValue native_rfidLoad(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "RFID"); }
JSValue native_rfidRead(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "RFID"); }
JSValue native_rfidReadUID(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "RFID"); }
JSValue native_rfidSave(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "RFID"); }
JSValue native_rfidWrite(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "RFID"); }
JSValue native_rfid_AddMifareKey(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "RFID"); }
JSValue native_srixClear(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "RFID"); }
JSValue native_srixLoad(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "RFID"); }
JSValue native_srixRead(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "RFID"); }
JSValue native_srixSave(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "RFID"); }
JSValue native_srixWrite(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "RFID"); }
JSValue native_srixWriteBlock(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "RFID"); }
JSValue native_nrf24Begin(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "NRF24"); }
JSValue native_nrf24IsConnected(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "NRF24"); }
JSValue native_nrf24Receive(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "NRF24"); }
JSValue native_nrf24Send(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "NRF24"); }
JSValue native_nrf24SetChannel(JSContext *ctx, JSValue *, int, JSValue *) { return notAvailable(ctx, "NRF24"); }
}
#endif
