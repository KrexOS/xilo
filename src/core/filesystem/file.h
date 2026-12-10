// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef XILO_CORE_FILESYSTEM_FILE_H
#define XILO_CORE_FILESYSTEM_FILE_H

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "uefi/base/types.h"

// API ---------------------------------------------------------------------------------------------------------------------------------------------|
// Reads a whole file from the volume the loader booted from, path uses / separators e.g. /boot/kernel.elf
// The buffer has one extra zero byte after size so text files can be used as strings, free it with firmware_free
EFI_STATUS file_read_all(const char *path, void **buffer, UINTN *size);

#endif
