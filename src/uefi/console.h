// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef XILO_UEFI_CONSOLE_H
#define XILO_UEFI_CONSOLE_H

// PROJECT IMPORTS ---------------------------------------------------------------------------------------------------------------------------------|
#include "uefi/types.h"

// PROTOCOL ----------------------------------------------------------------------------------------------------------------------------------------|
typedef struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;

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
