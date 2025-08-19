#include "i2s.h"

#include "esp_log.h"
#include "badgevms/device.h"

#include "driver/i2s_std.h"
#include "driver/gpio.h"

#define TAG "i2s"



static int i2s_open(void *dev, path_t *path, int flags, mode_t mode) {
    ESP_LOGW(TAG, "open called");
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


