#include <stdio.h>
#include "badgevms/device.h"
#include "mario.h"


int main(int argc, char *argv[]) {
    ssize_t cnt;
    device_t *i2s_dev = device_get("I2S");
    if (!i2s_dev) {
        printf("I2S not found\n");
        return -1;
    }

    cnt = i2s_dev->_write(i2s_dev, 0, mario, sizeof(mario));
    printf("Written %zu\n", cnt);
    return 0;
}
