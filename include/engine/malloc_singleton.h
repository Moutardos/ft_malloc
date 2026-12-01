#pragma once

#include "stddef.h"

typedef struct s_zone_header t_zone_header;

// Singleton containing information like the
// starting memoryzone node or thread context
// Used for the global
typedef struct s_malloc_singleton
{
	int			   is_init;
	size_t		   page_size;
	size_t		   total_malloc;
	t_zone_header *start;
} t_malloc_singleton;

t_zone_header *get_memory_zones();
size_t		   get_page_size();
size_t		   get_total_malloc();
void		   add_total_malloc(long);
