// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef XILO_CORE_FIRMWARE_FIRMWARE_H
#define XILO_CORE_FIRMWARE_FIRMWARE_H

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "uefi/tables/system_table.h"

// API ---------------------------------------------------------------------------------------------------------------------------------------------|
// Stores the image handle and system table, must run once at the start of efi_main
void firmware_init(EFI_HANDLE image, EFI_SYSTEM_TABLE *system_table);

// Handle of the running loader image
EFI_HANDLE firmware_image(void);

// Allocates from the firmware pool, returns NULL on failure
void *firmware_alloc(UINTN size);

// Releases a buffer from firmware_alloc, NULL is ignored
void firmware_free(void *buffer);

// Looks up a protocol on a handle, out receives the protocol pointer
EFI_STATUS firmware_protocol(EFI_HANDLE handle, EFI_GUID *guid, void **out);

#endif
