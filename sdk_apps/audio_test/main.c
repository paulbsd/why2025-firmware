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
#include "badgevms/device.h"

#include <fcntl.h>
#include <dirent.h>
#include <sys/types.h>
#include <stdlib.h>

#define DEFAULT_WAV_PATH "SD0:mario-16k-16bit-mono.wav"
#define AUDIO_BUF 256


static void list_sd0(filesystem_device_t *sd0_dev) {
    path_t path_root;
    path_parse_result_t path_res = parse_path("SD0:", &path_root);

    if (path_res != PATH_PARSE_OK) {
	printf("Path parse error = %d\n", path_res);
	return;
    }
    DIR *dir_root = sd0_dev->_opendir(sd0_dev, &path_root);
    if (!dir_root) {
	printf("Dir open error\n");
    }

    printf("SD0 root:\n");
    while (true) {
	struct dirent *d_e = sd0_dev->_readdir(sd0_dev, dir_root);
	if (!d_e)
	    break;
	printf("%s\n", d_e->d_name);
    }
    sd0_dev->_closedir(sd0_dev, dir_root);

    path_free(&path_root);
}


void play_wav(filesystem_device_t *sd0_dev, int wav_fd, device_t *i2s_dev) {
    int16_t *buf = calloc(AUDIO_BUF, sizeof(int16_t));

    ssize_t ofs = sd0_dev->device._lseek(sd0_dev, wav_fd, 44, SEEK_SET);
    printf("Seek ofs = %d\n", ofs);
    free(buf);

    ofs = sd0_dev->device._read(sd0_dev, wav_fd, buf, sizeof(int16_t)*AUDIO_BUF);
    while (ofs > 0) {
	ofs = i2s_dev->_write(i2s_dev, 0, buf, ofs);
	ofs = sd0_dev->device._read(sd0_dev, wav_fd, buf, sizeof(int16_t)*AUDIO_BUF);
    }
}


int main(int argc, char *argv[]) {
    ssize_t cnt;
    device_t *i2s_dev = device_get("I2S");
    if (!i2s_dev) {
        printf("I2S not found\n");
        return -1;
    }

    filesystem_device_t *sd0_dev = (filesystem_device_t*)device_get("SD0");
    if (!sd0_dev) {
	printf("SD0 not found\n");
	return -1;
    }

    list_sd0(sd0_dev);
    path_t path;
    path_parse_result_t path_res = parse_path(DEFAULT_WAV_PATH, &path);
    if (path_res != PATH_PARSE_OK) {
	printf("Path parse error = %d\n", path_res);
	return -1;
    }
    int fd = sd0_dev->device._open(i2s_dev, &path, O_RDONLY, 0);
    if (fd < 0) {
	printf("File %s open error = %d\n", DEFAULT_WAV_PATH, fd);
	return -1;
    }

    play_wav(sd0_dev, fd, i2s_dev);
    sd0_dev->device._close(i2s_dev, fd);
    path_free(&path);

    return 0;
}
