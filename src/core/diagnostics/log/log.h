// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef XILO_CORE_DIAGNOSTICS_LOG_H
#define XILO_CORE_DIAGNOSTICS_LOG_H

// STANDARD HEADERS --------------------------------------------------------------------------------------------------------------------------------|
#include <stdarg.h>

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "uefi/tables/system_table.h"

// LEVELS ------------------------------------------------------------------------------------------------------------------------------------------|
#define LOG_LEVEL_DEBUG 0
#define LOG_LEVEL_INFO 1
#define LOG_LEVEL_WARN 2
#define LOG_LEVEL_ERROR 3

// Minimum level that gets printed, set with LOG_LEVEL=n in make
#ifndef XILO_LOG_LEVEL
#define XILO_LOG_LEVEL LOG_LEVEL_DEBUG
#endif

// API ---------------------------------------------------------------------------------------------------------------------------------------------|
void log_init(EFI_SYSTEM_TABLE *system_table);
void log_vwrite(int level, const char *fmt, va_list ap);

// One helper per level, printf-style
__attribute__((format(printf, 1, 2))) void log_debug(const char *fmt, ...);
__attribute__((format(printf, 1, 2))) void log_info(const char *fmt, ...);
__attribute__((format(printf, 1, 2))) void log_warn(const char *fmt, ...);
__attribute__((format(printf, 1, 2))) void log_error(const char *fmt, ...);

#endif
