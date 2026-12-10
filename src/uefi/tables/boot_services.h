// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef XILO_UEFI_TABLES_BOOT_SERVICES_H
#define XILO_UEFI_TABLES_BOOT_SERVICES_H

// PROJECT HEADERS ---------------------------------------------------------------------------------------------------------------------------------|
#include "uefi/base/types.h"

// BOOT SERVICES -----------------------------------------------------------------------------------------------------------------------------------|
// Full member order is kept so offsets are right, only the members called are typed, the rest are placeholders
typedef struct {
    EFI_TABLE_HEADER Hdr;

    // Task priority
    void *RaiseTPL;
    void *RestoreTPL;

    // Memory, AllocatePages and GetMemoryMap get typed at M4 and M5
    void *AllocatePages;
    void *FreePages;
    void *GetMemoryMap;
    EFI_STATUS (*AllocatePool)(EFI_MEMORY_TYPE PoolType, UINTN Size, void **Buffer);
    EFI_STATUS (*FreePool)(void *Buffer);

    // Events
    void *CreateEvent;
    void *SetTimer;
    void *WaitForEvent;
    void *SignalEvent;
    void *CloseEvent;
    void *CheckEvent;

    // Protocol handlers
    void *InstallProtocolInterface;
    void *ReinstallProtocolInterface;
    void *UninstallProtocolInterface;
    EFI_STATUS (*HandleProtocol)(EFI_HANDLE Handle, EFI_GUID *Protocol, void **Interface);
    void *Reserved;
    void *RegisterProtocolNotify;
    void *LocateHandle;
    void *LocateDevicePath;
    void *InstallConfigurationTable;

    // Images, ExitBootServices gets typed at M6
    void *LoadImage;
    void *StartImage;
    void *Exit;
    void *UnloadImage;
    void *ExitBootServices;

    // Miscellaneous
    void *GetNextMonotonicCount;
    void *Stall;
    void *SetWatchdogTimer;

    // Driver support
    void *ConnectController;
    void *DisconnectController;

    // Protocol open and close
    void *OpenProtocol;
    void *CloseProtocol;
    void *OpenProtocolInformation;

    // Library services
    void *ProtocolsPerHandle;
    void *LocateHandleBuffer;
    void *LocateProtocol;
    void *InstallMultipleProtocolInterfaces;
    void *UninstallMultipleProtocolInterfaces;

    // CRC and memory helpers
    void *CalculateCrc32;
    void *CopyMem;
    void *SetMem;
    void *CreateEventEx;
} EFI_BOOT_SERVICES;

#endif
