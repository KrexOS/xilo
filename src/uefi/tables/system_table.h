// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef XILO_UEFI_TABLES_SYSTEM_TABLE_H
#define XILO_UEFI_TABLES_SYSTEM_TABLE_H

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "uefi/base/types.h"
#include "uefi/protocols/console.h"
#include "uefi/tables/boot_services.h"

// SYSTEM TABLE ------------------------------------------------------------------------------------------------------------------------------------|
typedef struct {
    EFI_TABLE_HEADER Hdr;
    CHAR16 *FirmwareVendor;
    UINT32 FirmwareRevision;
    EFI_HANDLE ConsoleInHandle;
    void *ConIn;
    EFI_HANDLE ConsoleOutHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut;
    EFI_HANDLE StandardErrorHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *StdErr;
    void *RuntimeServices;
    EFI_BOOT_SERVICES *BootServices;
    UINTN NumberOfTableEntries;
    void *ConfigurationTable;
} EFI_SYSTEM_TABLE;

#endif
