// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef XILO_LIB_MEMORY_MEM_H
#define XILO_LIB_MEMORY_MEM_H

// STANDARD HEADERS --------------------------------------------------------------------------------------------------------------------------------|
#include <stddef.h>

// API ---------------------------------------------------------------------------------------------------------------------------------------------|
void *memcpy(void *dst, const void *src, size_t n);
void *memmove(void *dst, const void *src, size_t n);
void *memset(void *dst, int c, size_t n);
int memcmp(const void *a, const void *b, size_t n);

#endif
