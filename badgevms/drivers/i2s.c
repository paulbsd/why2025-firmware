#include "i2s.h"

#include "esp_log.h"
#include "badgevms/device.h"

#include "driver/i2s_std.h"
#include "driver/gpio.h"
#include "esp_random.h"

#define TAG "i2s"

#define I2S_PIN_DATA GPIO_NUM_27
#define I2S_PIN_BCLK GPIO_NUM_26
#define I2S_PIN_LRCK GPIO_NUM_25

#define I2S_PIN_MODE GPIO_NUM_24

i2s_chan_handle_t global_channel = NULL;


static int i2s_open(void *dev, path_t *path, int flags, mode_t mode) {
    ESP_LOGW(TAG, "open called");

    i2s_chan_handle_t tx_handle;
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    i2s_new_channel(&chan_cfg, &tx_handle, NULL);

    i2s_std_config_t std_tx_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(16000),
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
    esp_err_t res = i2s_channel_init_std_mode(tx_handle, &std_tx_cfg);
    if (res != ESP_OK) {
        ESP_LOGW(TAG, "Channel init error = %d", res);
        i2s_del_channel(tx_handle);
        return ESP_FAIL;
    }
    res = i2s_channel_enable(tx_handle);
    if (res != ESP_OK) {
        ESP_LOGW(TAG, "Channel enable error = %d", res);
        i2s_del_channel(tx_handle);
        return ESP_FAIL;
    }

    global_channel = tx_handle;
    return 0;
}

static int i2s_close(void *dev, int fd) {
    ESP_LOGW(TAG, "close fd=%d", fd);
    i2s_channel_disable(global_channel);
    i2s_del_channel(global_channel);
    global_channel = NULL;
    if (fd)
        return -1;
    return 0;
}

static ssize_t i2s_write(void *dev, int fd, void const *buf, size_t count) {
    ESP_LOGW(TAG, "write size=%zu", count);
    if (!global_channel)
        return 0;
    size_t written = 0;
    i2s_channel_write(global_channel, buf, count, &written, 256);
    return (ssize_t)written;
}

device_t *i2s_create(char const *name) {
    ESP_LOGW(TAG, "Initializing the I2S device");

    i2s_device_t *dev = calloc(1, sizeof(i2s_device_t));
    device_t	 *base_dev = (device_t*)dev;

    base_dev->type = DEVICE_TYPE_I2S;
    base_dev->_open = i2s_open;
    base_dev->_close = i2s_close;
    base_dev->_write = i2s_write;
    
    return (device_t*)dev;
}