/*
 * Copyright (c) 2025 The PureDarwin Project.
 * All rights reserved.
 *
 * @PUREDARWIN_LICENSE_HEADER_START@
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
 * IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 * @PUREDARWIN_LICENSE_HEADER_END@
 */

#ifndef _IOKIT_EFI_IOEFITYPES_H_
#define _IOKIT_EFI_IOEFITYPES_H_

#include <IOKit/IOTypes.h>

typedef struct {
    UInt32 data0;
    UInt16 data1;
    UInt16 data2;
    UInt8 data4[8];
} IOEFIGUID;

struct {
    UInt16 year;
    UInt8 month;
    UInt8 day;
    UInt8 hour;
    UInt8 minute;
    UInt8 second;
    UInt8 padding;
    UInt32 nanosecond;
    SInt32 timezone;
    UInt8 daylight;
    UInt8 padding2;
} typedef IOEFITime;

struct {
    UInt32 resolution;
    UInt32 accuracy;
    bool setsToZero;
} typedef IOEFITimeCapabilities;


enum {
    kIOEFITimeAdjustDaylight = (1 << 0),
    kIOEFITimeInDaylight = (1 << 1),
};

enum {
    kIOEFIVariableNonVolatile = (1 << 0),
};

enum {
    kIOEFIResetTypeCold = 0,
    kIOEFIResetTypeWarm,
    kIOEFIResetTypeShutdown,
    kIOEFIResetTypePlatformSpecific
} typedef IOEFIResetType;

#if __LP64__
typedef SInt64 IOEFINativeInteger;
typedef UInt64 IOEFINativeUInteger;
#else
typedef SInt32 IOEFINativeInteger;
typedef UInt32 IOEFINativeUInteger;
#endif

/* wchar_t? or is that unreliable? */
typedef SInt16 *IOEFIString;

#endif /* _IOKIT_EFI_IOEFITYPES_H_ */
