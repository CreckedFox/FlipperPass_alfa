#include "fp_usb_input.h"
#include "../core/fp_memory.h"
#include <furi.h>
#include <furi_hal.h>
#include <furi_hal_usb_cdc.h>
#include <stdatomic.h>

enum { InputPort = 1 };
static atomic_bool received;
static atomic_bool disconnected;

static void on_received(void* context) {
    UNUSED(context);
    atomic_store(&received, true);
}

static void on_state(void* context, CdcState state) {
    UNUSED(context);
    if(state == CdcStateDisconnected) atomic_store(&disconnected, true);
}

static CdcCallbacks input_callbacks = {
    .rx_ep_callback = on_received,
    .state_callback = on_state,
};

bool fp_usb_input_start(FpApp* app) {
    app->usb_previous = furi_hal_usb_get_config();
    // Do not take over a dual interface used by another application.
    if(app->usb_previous == &usb_cdc_dual || !furi_hal_usb_set_config(&usb_cdc_dual, NULL))
        return false;
    atomic_store(&received, false);
    atomic_store(&disconnected, false);
    app->usb_return = app->scene;
    app->scene = FpSceneUsbEntry;
    furi_hal_cdc_set_callbacks(InputPort, &input_callbacks, NULL);
    return true;
}

void fp_usb_input_stop(FpApp* app) {
    furi_hal_cdc_set_callbacks(InputPort, NULL, NULL);
    if(!furi_hal_usb_set_config(app->usb_previous, NULL)) app->status = FpStatusUnavailable;
    fp_secure_zero(app->usb_text, sizeof(app->usb_text));
    app->usb_length = 0;
    app->usb_hello = false;
    app->usb_ready = false;
    app->scene = app->usb_return;
}

bool fp_usb_input_poll(FpApp* app) {
    if(atomic_load(&disconnected)) {
        app->status = FpStatusUnavailable;
        fp_usb_input_stop(app);
        return true;
    }
    if(!atomic_exchange(&received, false)) return false;

    uint8_t packet[CDC_DATA_SZ];
    for(unsigned batch = 0; batch < 4 && app->scene == FpSceneUsbEntry && !app->usb_ready;
        ++batch) {
        int32_t count = furi_hal_cdc_receive(InputPort, packet, sizeof(packet));
        if(count <= 0) break;
        if(batch == 3) atomic_store(&received, true);
        for(int32_t i = 0; i < count && !app->usb_ready; ++i) {
            uint8_t ch = packet[i];
            if(ch == '\n') {
                if(!app->usb_hello && app->usb_length == 1 && app->usb_text[0] == '?') {
                    uint8_t reply[] = "FlipperPass input v1\n";
                    furi_hal_cdc_send(InputPort, reply, sizeof(reply) - 1);
                    fp_secure_zero(app->usb_text, sizeof(app->usb_text));
                    app->usb_length = 0;
                    app->usb_hello = true;
                } else if(app->usb_hello && app->usb_length) {
                    app->usb_ready = true;
                } else {
                    app->status = FpStatusInvalid;
                    fp_usb_input_stop(app);
                    break;
                }
            } else if(ch >= 32 && ch <= 126 && app->usb_length < FP_MASTER_MAX) {
                app->usb_text[app->usb_length++] = ch;
            } else {
                app->status = FpStatusInvalid;
                fp_usb_input_stop(app);
                break;
            }
        }
    }
    fp_secure_zero(packet, sizeof(packet));
    return true;
}
