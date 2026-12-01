#pragma once

#include <stdint.h>
#include <stddef.h>

// We display 8 nibbles per line, 16 bytes
#define HEXDUMP_ALIGN_BYTES	  16
#define HEXDUMP_ALIGN_NIBBLES 8
// Simple dump from the memory starting at addr
// @param skip don't display if multiple empty line
size_t hexdump(const void *ptr, size_t size, int skip);
