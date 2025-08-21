#pragma once

#include "badgevms/device.h"
#include "driver/i2s_std.h"

typedef struct {
    device_t device;
    i2s_chan_handle_t channel;
} i2s_device_t;

device_t* i2s_create(char const* name);
