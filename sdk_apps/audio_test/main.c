#include <stdio.h>
#include "badgevms/device.h"
//#include <hal/i2s_hal.h>

int main(int argc, char *argv[]) {
    printf("Hello BadgeVMS world!\n");
    device_t *i2s_dev = device_get("I2S");
    if (i2s_dev != NULL) {
	printf("Device got\n");
    }
    return 0;
}
