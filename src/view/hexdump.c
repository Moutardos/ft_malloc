#include "libft.h"
#include "hexdump.h"

static int is_zero_line(const uint8_t *line, size_t len)
{
	size_t i;

	if (len < HEXDUMP_ALIGN_BYTES)
		return 0;
	i = 0;
	while (i < len)
	{
		if (line[i] != 0)
			return 0;
		i++;
	}
	return 1;
}

// Return 0 if empty line
static size_t display_line(const uint8_t *line, size_t len)
{
	size_t	 i;
	uint16_t word; // contains a nibble
	size_t	 total;

	i = 0;
	total = 0;
	while (i < HEXDUMP_ALIGN_BYTES)
	{
		// print a nibble
		if (i + 1 < len)
		{
			// Little endian
			word = ((uint16_t)line[i] << 8) | (uint16_t)line[i + 1];
			total += word;
			ft_printf("%04x ", word);
		}
		// print a byte
		else if (i < len)
		{
			total += line[i];
			ft_printf("%02x ", line[i]);
		}
		else
		{
			ft_printf("    ");
		}
		i += 2;
	}
	ft_printf("\n");
	return total;
}

// We suppose the memory to be aligned
size_t hexdump(const void *ptr, size_t size, int skip)
{
	const uint8_t *ptr_view;
	size_t		   remaining;
	size_t		   cursor;
	size_t		   prev_was_zero;
	size_t		   zero_streak;
	if (!ptr)
	{
		return 0;
	}
	// We'll travel ptr byte by byte
	ptr_view = (const uint8_t *)ptr;
	zero_streak = 0;
	prev_was_zero = 0;
	for (cursor = 0; cursor < size; cursor += remaining)
	{
		remaining = size - cursor;
		// We always print HEXDUMP_ALIGN nibbles
		if (remaining > HEXDUMP_ALIGN_BYTES)
		{
			remaining = HEXDUMP_ALIGN_BYTES;
		}
		if (skip && prev_was_zero)
		{
			if (is_zero_line(ptr_view + cursor, remaining))
			{
				if (!zero_streak)
				{
					ft_printf(". . .\n");
					zero_streak = 1;
				}
				else
				{
				}
			}
		}
		else 
		{
			zero_streak = 0;
			ft_printf("%05x: ", cursor);
			prev_was_zero = display_line(ptr_view + cursor, remaining) == 0;
		}
	}
	return cursor;
}
