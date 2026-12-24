#ifndef BEBOX_H
#define BEBOX_H

#include <stdint.h>
#include "../../file_io.h"

#define BEBOX_CDROM_SLOT 1
#define BEBOX_NVRAM_SLOT 4
#define BEBOX_NVRAM_SIZE 512

char is_bebox(void);
void bebox_remember_nvram(const char *name);
void bebox_mount_nvram(const char *name);
void bebox_init(void);
void bebox_poll(void);
int  bebox_sd_service(int disk, fileTYPE *f, int op, uint64_t lba, int sz, int ack);

#endif
