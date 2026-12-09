// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef XILO_LIB_TEXT_STRING_H
#define XILO_LIB_TEXT_STRING_H

// LIBRARIES ---------------------------------------------------------------------------------------------------------------------------------------|
#include <stddef.h>

// API ---------------------------------------------------------------------------------------------------------------------------------------------|
size_t strlen(const char *s);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, size_t n);

#endif
