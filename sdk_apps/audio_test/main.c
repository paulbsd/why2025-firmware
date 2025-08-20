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

    int fd = i2s_dev->_open(i2s_dev, NULL, 0, 0);
    if (fd < 0) {
        printf("Open error %d\n", fd);
        return -1;
    }

    cnt = i2s_dev->_write(i2s_dev, fd, mario, sizeof(mario));
    printf("Written %zu\n", cnt);

    i2s_dev->_close(i2s_dev, fd);
    return 0;
}
