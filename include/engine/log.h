#pragma once

// We only log when compiled as debug

#ifdef DEBUG
 #define LOG(fmt, ...)	  printf("[DEBUG] " fmt, __VA_ARGS__)
 #define LOG_ERR(fmt, ...) printf("[ERR] " fmt, __VA_ARGS__)
#else
 // (void) to stop warning
 #define LOG(...)	 (void) 0
 #define LOG_ERR(...) (void) 0
#endif
