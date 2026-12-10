// SPDX-License-Identifier: GPL-3.0-or-later

// STANDARD HEADERS --------------------------------------------------------------------------------------------------------------------------------|
#include <stddef.h>

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "core/firmware/firmware.h"

// STATE -------------------------------------------------------------------------------------------------------------------------------------------|
static EFI_HANDLE image_handle;
static EFI_SYSTEM_TABLE *table;

// FIRMWARE ACCESS ---------------------------------------------------------------------------------------------------------------------------------|
void firmware_init(EFI_HANDLE image, EFI_SYSTEM_TABLE *system_table) {
    image_handle = image;
    table = system_table;
}

EFI_HANDLE firmware_image(void) {
    return image_handle;
}

// MEMORY AND PROTOCOLS ----------------------------------------------------------------------------------------------------------------------------|
void *firmware_alloc(UINTN size) {
    void *buffer = NULL;
    EFI_STATUS status = table->BootServices->AllocatePool(EfiLoaderData, size, &buffer);

    return EFI_ERROR(status) ? NULL : buffer;
}

void firmware_free(void *buffer) {
    if (buffer != NULL) {
        table->BootServices->FreePool(buffer);
    }
}

EFI_STATUS firmware_protocol(EFI_HANDLE handle, EFI_GUID *guid, void **out) {
    return table->BootServices->HandleProtocol(handle, guid, out);
}
