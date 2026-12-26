#include <stdio.h>
#include <string.h>
#include <strings.h>

#include "../../user_io.h"
#include "../../file_io.h"
#include "../../menu.h"
#include "maciifx.h"

static char nvram_cfg_path[1024] = {};

char is_maciifx(void)
{
	static int type = 0;
	if (!type)
	{
		const char *n0 = user_io_get_core_name(0);
		const char *n1 = user_io_get_core_name(1);
		type = (!strncasecmp(n0, "MacIIfx", 7) || !strncasecmp(n1, "MacIIfx", 7)) ? 1 : 2;
	}
	return type == 1;
}

void maciifx_remember_nvram(const char *name)
{
	snprintf(nvram_cfg_path, sizeof(nvram_cfg_path), "%s", name ? name : "");
}

void maciifx_mount_nvram(const char *name)
{
	if (!is_maciifx()) return;
	create_path(SAVE_DIR, CoreName2);
	user_io_set_index(MACIIFX_NVRAM_SLOT);
	if (name && name[0])
		user_io_file_mount(name, MACIIFX_NVRAM_SLOT, 1, 0);
	else
		user_io_file_mount("", MACIIFX_NVRAM_SLOT);
}

void maciifx_init(void)
{
	if (!is_maciifx()) return;

	char path[1024];
	create_path(SAVE_DIR, CoreName2);
	if (nvram_cfg_path[0])
		snprintf(path, sizeof(path), "%s", nvram_cfg_path);
	else
		snprintf(path, sizeof(path), "%s/%s/MacIIfx.nvr", SAVE_DIR, CoreName2);

	nvram_cfg_path[0] = 0;
	user_io_set_index(MACIIFX_NVRAM_SLOT);
	user_io_file_mount(path, MACIIFX_NVRAM_SLOT, 1, 0);
	StoreIdx_S(MACIIFX_NVRAM_SLOT, path);
}
