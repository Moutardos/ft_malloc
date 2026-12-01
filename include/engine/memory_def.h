#pragma once
#include <unistd.h>

// Minimum of allocation possible in a zone
#define NB_ALLOC 100

// Maximum alloc sizes for TINY and SMALL in bytes
#define TINY_MAX_ALLOC	512	 // 500bytes
#define SMALL_MAX_ALLOC 1024 // 1kilobytes

// Threshold to determine when a block goes to LARGE
#define LARGE_BLOCK_THRESHOLD (SMALL_MAX_ALLOC + 1)
// Similar to  MMAP_TRESHOLD in stdc malloc

#define ALIGN_VALUE		  16
#define DEFAULT_PAGE_SIZE 4096

typedef enum e_zonetype
{
	TINY,
	SMALL,
	LARGE,
	// If memory asked is over LARGE_BLOCK_THRESHOLD
	OVER,
} t_zonetype;

t_zonetype mem_to_zonetype(size_t mem);

size_t block_max_alloc(t_zonetype zone_type);

// Return a null ended char * matching the zone type
char *memory_zone_str(t_zonetype zone_type);

size_t align_up(size_t n, size_t align);
