#include "libft.h"
#include "engine/malloc_singleton.h"
#include "view/show_alloc_mem.h"
#include "engine/memory_zones.h"
#include "hexdump.h"

// OUTPUT:
// TINY : 0xA0000
static void print_zone_header(const t_zone_header *zone_header)
{
	ft_printf("%s : 0x%X\n",
			  memory_zone_str(zone_header->zone_type),
			  ((uint64_t)zone_header));
}

// OUTPUT:
// 0xA0020 - 0xA004A : 42 bytes
// 0xA006A - 0xA00BE : 84 bytes
static void print_block(const t_block_header *block_header)
{
	// Ignore the header
	const uint8_t *start = (const uint8_t *)(block_header + 1);
	const uint8_t *end = start + block_header->size;
	ft_printf("0x%X - 0x%X : %u bytes\n", start, end, block_header->size);
}

static void print_zone(const t_zone_header *zone)
{
	t_block_header *block = zone->start;

	print_zone_header(zone);
	while (block && block->is_not_free)
	{
		print_block(block);
		// HEXDUMP OF BLOCK DATA
		hexdump(block + 1, block->size, 1);
		block = block->next;
	}
}

void show_alloc_mem()
{
	const t_zone_header *zone = get_memory_zones();
	size_t				 total_malloc = get_total_malloc();

	while (zone)
	{
		print_zone(zone);
		zone = zone->next;
	}
	ft_printf("Total : %u bytes\n", total_malloc);
}
