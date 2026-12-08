// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef XILO_UEFI_TYPES_H
#define XILO_UEFI_TYPES_H

// TYPES -------------------------------------------------------------------------------------------------------------------------------------------|
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef unsigned long long UINT64;
typedef unsigned long long UININ;
typedef unsigned short CHAR16;
typedef void *EFI_HANDLE;
typedef UININ EFI_STATUS;

typedef struct {
    UINT32 Data1;
    UINT16 Data2;
    UINT16 Data3;
    UINT8 Data4[8];
} EFI_GUID;

typedef struct {
    UINT64 Signature;
    UINT32 Revision;
    UINT32 HeaderSize;
    UINT32 CRC32;
    UINT32 Reserved;
} EFI_TABLE_HEADER;

// STATUS CODES ------------------------------------------------------------------------------------------------------------------------------------|
#define EFI_SUCCESS 0
#define EFI_ERROR_BIT 0x8000000000000000ULL

#endif
