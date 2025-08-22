/* This file is part of BadgeVMS
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

#include "badgevms/device.h"
#include "driver/i2s_std.h"

// maximum amount of channels we can open
#define I2S_MAX_CHANNELS 16

typedef struct {
    device_t device;
    // channel handle is a pointer, so we're using NULL as indication of empty entry in the channels table
    i2s_chan_handle_t channels[I2S_MAX_CHANNELS];
} i2s_device_t;

device_t* i2s_create(char const* name);
