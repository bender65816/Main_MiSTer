#include <strings.h>

#include "../../user_io.h"
#include "pentium.h"
#include "pentium_enet.h"

char is_pentium_pc(void)
{
	static int type = 0;
	if (!type && (user_io_get_core_name(0)[0] || user_io_get_core_name(1)[0]))
	{
		type = (!strcasecmp(user_io_get_core_name(0), "Pentium-PC") ||
		        !strcasecmp(user_io_get_core_name(1), "Pentium-PC")) ? 1 : 2;
		if (type == 1) core_poll = pentium_poll;
	}
	return type == 1;
}

void pentium_poll(void)
{
	if (!is_pentium_pc()) return;
	pentium_enet_poll();
}
