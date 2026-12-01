#include <sys/resource.h>
#include "engine/memory_def.h"

// Functions related to the different type created for the malloc engine

t_zonetype mem_to_zonetype(size_t mem)
{
	if (mem < TINY_MAX_ALLOC)
	{
		return TINY;
	}
	if (mem < SMALL_MAX_ALLOC)
	{
		return SMALL;
	}
	struct rlimit limit;
	// return soft limit
	if (getrlimit(RLIMIT_AS, &limit))
	{
		// fail err
		return OVER;
	}
	if (mem < limit.rlim_cur)
	{
		return LARGE;
	}
	// ERR
	return OVER;
}

size_t block_max_alloc(t_zonetype zone_type)
{
	switch (zone_type)
	{
	case TINY:
		return TINY_MAX_ALLOC;
	case SMALL:
		return SMALL_MAX_ALLOC;
	default:
		// not used
		return 0;
	}
}

char *memory_zone_str(t_zonetype zone_type)
{
	static char *map_zone_type_str[3] = {"TINY", "SMALL", "LARGE"};
	return map_zone_type_str[zone_type];
}

size_t align_up(size_t n, size_t align)
{
	// make sure that n is a higher multiple of align
	// Doesnt work if align is not a power of 2
	return ((n + (align - 1)) & ~(align - 1));
}
