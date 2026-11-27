#pragma once
#include "fp_app.h"

bool fp_usb_input_start(FpApp* app);
bool fp_usb_input_poll(FpApp* app);
void fp_usb_input_stop(FpApp* app);
