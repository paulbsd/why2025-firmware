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

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "badgevms/device.h"

#include <fcntl.h>
#include <dirent.h>
#include <sys/types.h>

#define SD0_WAV_PATH "SD0:mario-16k-16bit-mono.wav"
#define WAV_DIR "APPS:[AUDIO_TEST]"
#define APP_WAV_PATH "APPS:[AUDIO_TEST]tada-16k-16bit-mono.wav"
#define AUDIO_BUF 256


static void list_wav_dir() {
    DIR *dir_root = opendir(WAV_DIR);
    printf("Contents of %s:\n", WAV_DIR);
    while (true) {
	struct dirent *d_e = readdir(dir_root); 
	if (!d_e)
	    break;
	printf("%s\n", d_e->d_name);
    }
    closedir(dir_root);
}


void play_wav(int wav_fd, device_t *i2s_dev, int i2s_fd) {
    int16_t *buf = calloc(AUDIO_BUF, sizeof(int16_t));

    ssize_t ofs = lseek(wav_fd, 44, SEEK_SET);
    printf("Seek ofs = %d\n", ofs);

    ofs = read(wav_fd, buf, sizeof(int16_t)*AUDIO_BUF);
    while (ofs > 0) {
	ofs = i2s_dev->_write(i2s_dev, i2s_fd, buf, ofs);
	ofs = read(wav_fd, buf, sizeof(int16_t)*AUDIO_BUF);
    }
    close(wav_fd);
    free(buf);
}


int main(int argc, char *argv[]) {
    ssize_t cnt;
    device_t *i2s_dev = device_get(DEVICE_AUDIO0);
    if (!i2s_dev) {
        printf("I2S not found\n");
        return -1;
    }

    int i2s_fd = i2s_dev->_open(i2s_dev, NULL, 16000, AUDIO_MODE_MONO);
    if (i2s_fd < 0) {
	printf("Error opening I2S cahnnel");
	return -1;
    }

    int wav_fd = open(SD0_WAV_PATH, O_RDONLY, 0);
    if (wav_fd >= 0) {
	play_wav(wav_fd, i2s_dev, i2s_fd);
	return 0;
    }

    list_wav_dir();
    wav_fd = open(APP_WAV_PATH, O_RDONLY, 0);
    if (wav_fd >= 0)
	play_wav(wav_fd, i2s_dev, i2s_fd);

    i2s_dev->_close(i2s_dev, i2s_fd);
    return 0;
}
