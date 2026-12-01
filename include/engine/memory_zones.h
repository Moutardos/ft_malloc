#pragma once

#include <unistd.h>
#include "memory_block.h"
#include "memory_def.h"

// Header for the memory zone
typedef struct s_zone_header
{
	t_zonetype zone_type;
	size_t	   block_size;
	size_t	   total_size;
	// Free space starting from top block
	size_t free_space;
	// Free space
	size_t free_space_true;
	// Top of the stack, next available block
	t_block_header		 *start;
	t_block_header		 *top;
	struct s_zone_header *next;
} t_zone_header;

// Find the correct memory zone for the size asked in bytes.
// @return: the adress which is guaranteed to have at least mem_asked of memory
// else NULL
void *allocate_block(size_t mem_asked);
