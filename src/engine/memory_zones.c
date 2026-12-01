#include <sys/mman.h>
#include <stdint.h>

#include "engine/memory_zones.h"
#include "engine/memory_def.h"
#include "engine/malloc_singleton.h"

static t_zone_header *allocate_zone(size_t nb_block, size_t block_size)
{
	size_t		   zone_size;
	t_zone_header *zone_ptr;
	zone_size = align_up(sizeof(t_zone_header) +
							 (nb_block * (sizeof(t_block_header) + block_size)),
						 get_page_size());

	// MAP PRIVATE -> not acessible by other process
	// MAP ANON -> set everything to 0
	zone_ptr = mmap(
		NULL, zone_size, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);

	if (zone_ptr == MAP_FAILED)
	{
		return NULL;
	}
	zone_ptr->total_size = zone_size;
	return zone_ptr;
}

// Allocate the zone memory and fill the header
static t_zone_header *create_zone(t_zone_header **link_to, t_zonetype type)
{
	// The maximum a block can store
	size_t block_max = align_up(block_max_alloc(type), ALIGN_VALUE);
	size_t nb_block = 1; // The zone is either 1 big block (if LARGE), else 100
	if (type != LARGE)
	{
		nb_block = 100;
	}
	size_t zone_hdr_aligned = align_up(sizeof(t_zone_header), ALIGN_VALUE);
	t_zone_header *zone_ptr;

	zone_ptr = allocate_zone(nb_block, block_max);
	if (!zone_ptr)
	{
		// TODO: ERR
		return NULL;
	}
	zone_ptr->block_size = block_max;
	zone_ptr->zone_type = type;
	// TODO : keep start at begining (free)
	zone_ptr->start =
		(t_block_header *)((uint8_t *)zone_ptr + zone_hdr_aligned);
	zone_ptr->top = zone_ptr->start;
	zone_ptr->next = NULL;
	*link_to = zone_ptr;
	return zone_ptr;
}

// TODO: see if use int for errors
// TODO: Better organization, srp
static t_zone_header *find_zone(t_zonetype type)
{
	t_zone_header  *zone_ptr = get_memory_zones();
	// link_to is the link from the previous node to the new zone if created
	t_zone_header **link_to = &zone_ptr;

	if (type == OVER)
	{
		// ERR mem is too big
		return NULL;
	}
	// Look for the correct zone header until it's found
	while (zone_ptr != NULL && (type == LARGE || zone_ptr->zone_type != type))
	{
		link_to = &zone_ptr->next;
		zone_ptr = zone_ptr->next;
	}
	// If the zone wasn't found, create it
	if (zone_ptr == NULL)
	{
		zone_ptr = create_zone(link_to, type);
	}
	return zone_ptr;
}

void *allocate_block(size_t mem_asked)
{
	t_zone_header  *zone_ptr;
	t_block_header *block;
	t_zonetype		type = mem_to_zonetype(mem_asked);

	zone_ptr = find_zone(type);
	if (zone_ptr == NULL)
	{
		// ERR
		return NULL;
	}
	block = zone_ptr->top;

	// TODO: add a error  return to set_block,
	// curr return NULL if good
	set_block(block, mem_asked);

	add_total_malloc(zone_ptr->block_size);
	// The start of the block is just after the header
	return block + 1;
}
