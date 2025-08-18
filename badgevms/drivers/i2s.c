#include "i2s.h"

#include "esp_log.h"

#define TAG "i2s"

device_t *i2s_create(char const *name) {
    ESP_LOGW(TAG, "Initializing");

    device_t	*base_dev = calloc(1, sizeof(device_t));
    return base_dev;
}


