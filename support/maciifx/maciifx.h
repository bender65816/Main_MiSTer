#ifndef MACIIFX_H
#define MACIIFX_H

#define MACIIFX_NVRAM_SLOT 6

char is_maciifx(void);
void maciifx_remember_nvram(const char *name);
void maciifx_mount_nvram(const char *name);
void maciifx_init(void);

#endif
