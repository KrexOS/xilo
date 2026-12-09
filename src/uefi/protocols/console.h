// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef XILO_UEFI_PROTOCOLS_CONSOLE_H
#define XILO_UEFI_PROTOCOLS_CONSOLE_H

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "uefi/base/types.h"

// TEXT OUTPUT PROTOCOL ----------------------------------------------------------------------------------------------------------------------------|
typedef struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;

// Firmware text console, unused members are void * placeholders that keep the layout right
struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL {
    void *Reset;
    EFI_STATUS (*OutputString)(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This, CHAR16 *String);
    void *TestString;
    void *QueryMode;
    void *SetMode;
    void *SetAttribute;
    void *ClearScreen;
    void *SetCursorPosition;
    void *EnableCursor;
    void *Mode;
};

#endif
