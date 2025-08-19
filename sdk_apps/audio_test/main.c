#include <stdio.h>
#include "badgevms/device.h"

unsigned int buf[128];


int main(int argc, char *argv[]) {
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

    ssize_t cnt = i2s_dev->_write(i2s_dev, fd, &buf, sizeof(buf));
    printf("Written %zu", cnt);

    i2s_dev->_close(i2s_dev, fd);
    return 0;
}
