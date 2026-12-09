// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef XILO_LIB_TEXT_FORMAT_H
#define XILO_LIB_TEXT_FORMAT_H

// STANDARD HEADERS --------------------------------------------------------------------------------------------------------------------------------|
#include <stdarg.h>

// API ---------------------------------------------------------------------------------------------------------------------------------------------|
typedef void (*format_put_fn)(char c, void *ctx);

// Supports %c %s %d %u %x %p %% with l/ll and 0/width, e.g. %08x, %llx
void vformat(format_put_fn put, void *ctx, const char *fmt, va_list ap);

#endif
