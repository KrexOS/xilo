// SPDX-License-Identifier: GPL-3.0-or-later

// PROJECT IMPORTS ---------------------------------------------------------------------------------------------------------------------------------|
#include "uefi/types.h"
#include "uefi/system_table.h"

// ENTRY POINT -------------------------------------------------------------------------------------------------------------------------------------|
EFI_STATUS efi_main(EFI_HANDLE image, EFI_SYSTEM_TABLE *system_table) {
    (void)image;

    system_table->ConOut->OutputString(system_table->ConOut, u"XILO 0.1: Hello UEFI\r\n");

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
