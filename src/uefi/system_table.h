// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef XILO_UEFI_SYSTEM_TABLE_H
#define XILO_UEFI_SYSTEM_TABLE_H

// PROJECT IMPORTS ---------------------------------------------------------------------------------------------------------------------------------|
#include "uefi/types.h"
#include "uefi/console.h"

// SYSTEM TABLE ------------------------------------------------------------------------------------------------------------------------------------|
typedef struct {
    EFI_TABLE_HEADER Hdr;
    CHAR16 *FirmwareVendor;
    UINT32 FirmwareRevision;
    EFI_HANDLE ConsoleInHandle;
    void *ConIn;
    EFI_HANDLE ConsoleOutHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut;
} EFI_SYSTEM_TABLE;

#endif
