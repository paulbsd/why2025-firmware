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

#include "i2s.h"

#include "esp_log.h"
#include "esp_err.h"
#include "badgevms/device.h"

#include "driver/i2s_std.h"
#include "driver/gpio.h"
#include "esp_random.h"

#define TAG "i2s"

#define I2S_PIN_DATA GPIO_NUM_27
#define I2S_PIN_BCLK GPIO_NUM_26
#define I2S_PIN_LRCK GPIO_NUM_25

#define I2S_PIN_MODE GPIO_NUM_24

#define I2S_SAMPLE_HZ 16000
#define I2S_WRITE_TIMEOUT_MS 256


static ssize_t i2s_write(void *dev, int fd, void const *buf, size_t count) {
    i2s_device_t *i2s_dev = (i2s_device_t*)dev;

    if (!i2s_dev || !i2s_dev->channel) {
	ESP_LOGW(TAG, "write: Device was not initialized");
	return 0;
    }
    size_t written = 0;
    esp_err_t err = i2s_channel_write(i2s_dev->channel, buf, count, &written, I2S_WRITE_TIMEOUT_MS);
    if (err != ESP_OK) {
	ESP_LOGW(TAG, "write error: %s", esp_err_to_name(err));
	return -1;
    }
    return (ssize_t)written;
}


static void i2s_destroy(void *dev) {
    i2s_device_t *i2s_dev = (i2s_device_t*)dev;

    if (!i2s_dev || !i2s_dev->channel) {
	ESP_LOGW(TAG, "destroy: Device was not initialized");
	return;
    }
    i2s_channel_disable(i2s_dev->channel);
    i2s_del_channel(i2s_dev->channel);
    i2s_dev->channel = NULL;
    ESP_LOGW(TAG, "I2S device deinitialized");
}


device_t *i2s_create(char const *name) {
    ESP_LOGW(TAG, "Initializing the I2S device");

    esp_err_t     err;
    i2s_device_t *dev = calloc(1, sizeof(i2s_device_t));
    device_t	 *base_dev = (device_t*)dev;

    // base device initialization
    base_dev->type = DEVICE_TYPE_AUDIO;
    base_dev->_write = i2s_write;
    base_dev->_destroy = i2s_destroy;

    // i2s channel initialization
    i2s_chan_handle_t channel = NULL;
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    chan_cfg.auto_clear = true;
    err = i2s_new_channel(&chan_cfg, &channel, NULL);
    if (err != ESP_OK) {
	ESP_LOGW(TAG, "Channel creation error: %s", esp_err_to_name(err));
	free(dev);
	return NULL;
    }

    i2s_std_config_t std_tx_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(I2S_SAMPLE_HZ),
        .slot_cfg = I2S_STD_MSB_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO),
        .gpio_cfg = {
            .mclk = I2S_PIN_MODE,
            .bclk = I2S_PIN_BCLK,
            .ws = I2S_PIN_LRCK,
            .dout = I2S_PIN_DATA,
            .din = I2S_GPIO_UNUSED,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv = false,
            },
        },
    };
    err = i2s_channel_init_std_mode(channel, &std_tx_cfg);
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "Channel init error: %s", esp_err_to_name(err));
        i2s_del_channel(channel);
	free(dev);
        return NULL;
    }
    err = i2s_channel_enable(channel);
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "Channel enable error: %s", esp_err_to_name(err));
        i2s_del_channel(channel);
	free(dev);
        return NULL;
    }
    dev->channel = channel;
    ESP_LOGW(TAG, "I2S initialized in %d Hz mono 16-bit mode", I2S_SAMPLE_HZ);   
    return (device_t*)dev;
}
