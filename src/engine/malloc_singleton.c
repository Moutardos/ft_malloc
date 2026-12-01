#include <unistd.h>
#include "engine/malloc_singleton.h"
#include "engine/memory_zones.h"
#include "engine/log.h"

static t_malloc_singleton g_malloc = {0};

void add_total_malloc(long mem)
{
	if ((long) g_malloc.total_malloc + mem < 0)
	{
		// ERR LOG
		LOG_ERR("[Malloc_singleton] can't add `%d` memory, would be negative",
				mem);
		return;
	}
	g_malloc.total_malloc += mem;
}

void init_malloc(void)
{
	if (g_malloc.is_init)
	{
		return;
	}
	g_malloc.page_size = (size_t)sysconf(_SC_PAGESIZE);
	g_malloc.is_init = 1;
}

t_zone_header *get_memory_zones()
{
	if (!g_malloc.is_init)
	{
		init_malloc();
	}
	return g_malloc.start;
}
size_t get_total_malloc()
{
	if (!g_malloc.is_init)
	{
		init_malloc();
	}
	return g_malloc.total_malloc;
}

size_t get_page_size()
{
	if (!g_malloc.is_init)
	{
		init_malloc();
	}
	return g_malloc.page_size;
}
