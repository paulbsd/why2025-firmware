#include "i2s.h"

#include "esp_log.h"
#include "badgevms/device.h"

#include "driver/i2s_pdm.h"
#include "driver/gpio.h"

#define TAG "i2s"


static int i2s_open(void *dev, path_t *path, int flags, mode_t mode) {
    ESP_LOGW(TAG, "open called");

    i2s_chan_handle_t tx_handle;
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    i2s_new_channel(&chan_cfg, &tx_handle, NULL);

    i2s_pdm_tx_config_t pdm_tx_cfg = {
        .clk_cfg = I2S_PDM_TX_CLK_DEFAULT_CONFIG(16000),
        .slot_cfg = I2S_PDM_TX_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO),
        .gpio_cfg = {
            .clk = GPIO_NUM_26,
            .dout = GPIO_NUM_27,
            .invert_flags = {
                .clk_inv = false,
            },
        },
    };
    esp_err_t res = i2s_channel_init_pdm_tx_mode(tx_handle, &pdm_tx_cfg);
    if (res == ESP_OK) {
        ESP_LOGW(TAG, "Init ok");
    } else {
        ESP_LOGW(TAG, "Init error = %d", res);
    }
    // TODO: fix memory leak
    return 0;
}

static int i2s_close(void *dev, int fd) {
    ESP_LOGW(TAG, "close fd=%d", fd);
    if (fd)
	return -1;
    return 0;
}

static ssize_t i2s_write(void *dev, int fd, void const *buf, size_t count) {
    ESP_LOGW(TAG, "write size=%zu", count);
    return 0;
}

device_t *i2s_create(char const *name) {
    ESP_LOGW(TAG, "Initializing the I2S device");
    
    i2s_device_t *dev = calloc(1, sizeof(i2s_device_t));
    device_t	 *base_dev = (device_t*)dev;

    base_dev->type = DEVICE_TYPE_I2S;
    base_dev->_open = i2s_open;
    base_dev->_close = i2s_close;
    base_dev->_write = i2s_write;
//    base_dev->_read = i2s_read;
//    base_dev->_lseek = i2s_lseek;
//    base_dev->_destroy = i2s_destroy;
    
    return (device_t*)dev;
}