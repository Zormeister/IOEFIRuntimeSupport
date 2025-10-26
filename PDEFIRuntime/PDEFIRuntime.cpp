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
 *
 * Portions Copyright (c) 2009-2012 Apple Inc. All rights reserved.
 *
 * @APPLE_OSREFERENCE_LICENSE_HEADER_START@
 *
 * This file contains Original Code and/or Modifications of Original Code
 * as defined in and that are subject to the Apple Public Source License
 * Version 2.0 (the 'License'). You may not use this file except in
 * compliance with the License. The rights granted to you under the License
 * may not be used to create, or enable the creation or redistribution of,
 * unlawful or unlicensed copies of an Apple operating system, or to
 * circumvent, violate, or enable the circumvention or violation of, any
 * terms of an Apple operating system software license agreement.
 *
 * Please obtain a copy of the License at
 * http://www.opensource.apple.com/apsl/ and read it before using this file.
 *
 * The Original Code and all software distributed under the License are
 * distributed on an 'AS IS' basis, WITHOUT WARRANTY OF ANY KIND, EITHER
 * EXPRESS OR IMPLIED, AND APPLE HEREBY DISCLAIMS ALL SUCH WARRANTIES,
 * INCLUDING WITHOUT LIMITATION, ANY WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE, QUIET ENJOYMENT OR NON-INFRINGEMENT.
 * Please see the License for the specific language governing rights and
 * limitations under the License.
 *
 * @APPLE_OSREFERENCE_LICENSE_HEADER_END@
 */

#include <IOKit/IODeviceTreeSupport.h>
#include <IOKit/IOLib.h>
#include <pexpert/i386/efi.h>
#include "PDEFIRuntime.h"

/* God forbid a man have access to all of XNU's private functions. This needs KXLD to be modded. */
#if !__has_include(<i386/pal_routines.h>)

extern "C" {

struct pal_efi_registers {
    uint64_t rcx;
    uint64_t rdx;
    uint64_t r8;
    uint64_t r9;
    uint64_t rax;
};

kern_return_t
pal_efi_call_in_64bit_mode(uint64_t func,
                           struct pal_efi_registers *efi_reg,
                           void *stack_contents,
                           size_t stack_contents_size,                        /* 16-byte multiple */
                           uint64_t *efi_status);

kern_return_t
pal_efi_call_in_32bit_mode(uint32_t func,
                           struct pal_efi_registers *efi_reg,
                           void *stack_contents,
                           size_t stack_contents_size,                        /* 16-byte multiple */
                           uint32_t *efi_status);

};

#else
#include <i386/pal_routines.h>
#endif

#if __LP64__
#define pal_efi_call(f, r, sc, scs, es) pal_efi_call_in_64bit_mode(f, r, sc, scs, es)
#else
#define pal_efi_call(f, r, sc, scs, es) pal_efi_call_in_32bit_mode(f, r, sc, scs, es)
#endif

#define EFI_HIGH_BIT_64 (0x8000)

//---------------------------------------------------------------------------
// External variables
//---------------------------------------------------------------------------
extern "C" void *gPEEFIRuntimeServices;
extern "C" void *gPEEFISystemTable;

/* 128 KiB, the minimum as per the UEFI specification */
#define RUNTIME_STACK_SIZE (128 * 1024)

//---------------------------------------------------------------------------
// PDEFIRuntime
//---------------------------------------------------------------------------

OSDefineMetaClassAndStructors(PDEFIRuntime, IOEFIRuntimeSupport);

#define super IOEFIRuntimeSupport

//---------------------------------------------------------------------------
// PDEFIRuntime::init
//---------------------------------------------------------------------------
bool PDEFIRuntime::init()
{
    if (!super::init()) {
        return false;
    }
    
    fStackPool = IOMalloc(RUNTIME_STACK_SIZE);
    fStackPoolSize = RUNTIME_STACK_SIZE;
    
    return true;
}

//---------------------------------------------------------------------------
// PDEFIRuntime::free
//---------------------------------------------------------------------------
void PDEFIRuntime::free()
{
    IOFree(fStackPool, fStackPoolSize);

    super::free();
}

//---------------------------------------------------------------------------
// PDEFIRuntime::start
//---------------------------------------------------------------------------
bool PDEFIRuntime::start(IOService *provider)
{
    if (!super::start(provider)) {
        return false;
    }
    
    if (!gPEEFIRuntimeServices || !gPEEFISystemTable) {
        kprintf("EFIRT: PE has no EFI Runtime or System Table, bailing.");
        return false;
    }
    
    return true;
}

//---------------------------------------------------------------------------
// EfiStatus2IOReturn
//---------------------------------------------------------------------------
static IOReturn EfiStatus2IOReturn(EFI_STATUS_TYPE stat)
{
    if (sizeof(EFI_STATUS_TYPE) == 8 && stat) {
        stat &= 0x00000000FFFFFFFF;
        stat |= EFI_MAX_BIT;
    }
    
    switch (stat) {
        case EFI_SUCCESS:
            return kIOReturnSuccess;
        case EFI_LOAD_ERROR:
            return kIOReturnInternalError;
        case EFI_INVALID_PARAMETER:
        case EFI_INCOMPATIBLE_VERSION:
            return kIOReturnBadArgument;
        case EFI_UNSUPPORTED:
            return kIOReturnUnsupported;
        case EFI_BAD_BUFFER_SIZE:
            return kIOReturnNoMemory;
        case EFI_BUFFER_TOO_SMALL:
            return kIOReturnMessageTooLarge;
        case EFI_NOT_READY:
            return kIOReturnNotReady;
        case EFI_DEVICE_ERROR:
            return kIOReturnDeviceError;
        case EFI_WRITE_PROTECTED:
            return kIOReturnNotWritable;
        case EFI_OUT_OF_RESOURCES:
            return kIOReturnNoResources;
        case EFI_VOLUME_CORRUPTED:
        case EFI_PROTOCOL_ERROR:
            return kIOReturnInternalError;
        case EFI_VOLUME_FULL:
            return kIOReturnNoSpace;
        case EFI_NO_MEDIA:
        case EFI_MEDIA_CHANGED:
            return kIOReturnNoMedia;
        case EFI_NOT_FOUND:
            return kIOReturnNotFound;
        case EFI_ACCESS_DENIED:
            return kIOReturnNotPermitted;
        case EFI_NO_RESPONSE:
            return kIOReturnError;
        case EFI_NO_MAPPING:
            return kIOReturnNoMemory;
        case EFI_TIMEOUT:
            return kIOReturnTimeout;
        case EFI_NOT_STARTED:
            return kIOReturnNotReady;
        case EFI_ALREADY_STARTED:
            return kIOReturnStillOpen;
        case EFI_ABORTED:
            return kIOReturnAborted;
        case EFI_ICMP_ERROR:
        case EFI_TFTP_ERROR:
            return kIOReturnInvalid;
        case EFI_SECURITY_VIOLATION:
            return kIOReturnNotPrivileged;
        case EFI_CRC_ERROR:
            /* better ioret code? */
            return kIOReturnBadMessageID;
        default:
            break;
    }
    
    return kIOReturnInvalid;
}

//---------------------------------------------------------------------------
// IOReturn2EfiStatus
//---------------------------------------------------------------------------
static EFI_STATUS_TYPE IOReturn2EfiStatus(IOReturn code)
{
    EFI_STATUS_TYPE status = 0;
    
    switch (code) {
        case kIOReturnSuccess:
            return EFI_SUCCESS;
        case kIOReturnBadArgument:
            status = EFI_INVALID_PARAMETER;
            break;
        case kIOReturnAborted:
            status = EFI_ABORTED;
            break;
        case kIOReturnNotPermitted:
            status = EFI_ACCESS_DENIED;
            break;
        case kIOReturnNotPrivileged:
            status = EFI_SECURITY_VIOLATION;
            break;
        default:
            break;
    }
    
    if (sizeof(status) == 8) {
        status &= 0x000000000FFFFFFF;
        if (status) {
            status |= 0x8000000000000000;
        }
    }
    
    return status;
}

//---------------------------------------------------------------------------
// PDEFIRuntime::invokePalEfiCall
//---------------------------------------------------------------------------
kern_return_t PDEFIRuntime::invokePalEfiCall(EFI_FPTR_TYPE function,
                                             uint64_t rcx,
                                             uint64_t rdx,
                                             uint64_t r8,
                                             uint64_t r9,
                                             uint64_t arg5,
                                             EFI_STATUS_TYPE *status)
{
    pal_efi_registers regs = {rcx, rdx, r8, r9, 0};
    
    /* https://www.ired.team/miscellaneous-reversing-forensics/windows-kernel-internals/windows-x64-calling-convention-stack-frame */
    uint64_t *sp = (uint64_t *)((uint8_t *)fStackPool + 0x28);
    *sp = arg5;
    /* ^ God I hope this works. */

    return pal_efi_call(function, &regs, fStackPool, fStackPoolSize, status);
}

//---------------------------------------------------------------------------
// PDEFIRuntime::getTime
//---------------------------------------------------------------------------
IOReturn PDEFIRuntime::getTime(IOEFITime *time, IOEFITimeCapabilities *capabilities)
{
    EFI_STATUS_TYPE status;
    kern_return_t pal_code;
    EFI_RUNTIME_SERVICES *rt = (EFI_RUNTIME_SERVICES *)gPEEFIRuntimeServices;
    
    pal_code = invokePalEfiCall(rt->GetTime, (uint64_t)time, (uint64_t)capabilities, 0, 0, 0, &status);
    
    if (pal_code) {
        kprintf("EFIRT - [getTime]: PAL returned 0x%x", pal_code);
        return kIOReturnAborted;
    } else if (status) {
        kprintf("EFIRT - [getTime]: EFI returned 0x%llX", status);
        return EfiStatus2IOReturn(status);
    }

    return kIOReturnSuccess;
}

//---------------------------------------------------------------------------
// PDEFIRuntime::setTime
//---------------------------------------------------------------------------
IOReturn PDEFIRuntime::setTime(IOEFITime *time)
{
    EFI_STATUS_TYPE status;
    kern_return_t pal_code;
    EFI_RUNTIME_SERVICES *rt = (EFI_RUNTIME_SERVICES *)gPEEFIRuntimeServices;
    
    pal_code = invokePalEfiCall(rt->SetTime, (uint64_t)time, 0, 0, 0, 0, &status);
    
    if (pal_code) {
        kprintf("EFIRT - [setTime]: PAL returned 0x%x", pal_code);
        return kIOReturnAborted;
    } else if (status) {
        kprintf("EFIRT - [setTime]: EFI returned 0x%llX", status);
        return EfiStatus2IOReturn(status);
    }

    return kIOReturnSuccess;
}

//---------------------------------------------------------------------------
// PDEFIRuntime::getVariable
//---------------------------------------------------------------------------
IOReturn PDEFIRuntime::getVariable(IOEFIString *name,
                                   IOEFIGUID *guid,
                                   UInt32 *attributes,
                                   IOEFINativeUInteger *dataSize,
                                   void *data)
{
    EFI_STATUS_TYPE status;
    kern_return_t pal_code;
    EFI_RUNTIME_SERVICES *rt = (EFI_RUNTIME_SERVICES *)gPEEFIRuntimeServices;

    pal_code = invokePalEfiCall(rt->GetVariable, (uint64_t)name, (uint64_t)guid, (uint64_t)attributes, (uint64_t)dataSize, (uint64_t)data, &status);
    
    if (pal_code) {
        kprintf("EFIRT - [getVariable]: PAL returned 0x%x", pal_code);
        return kIOReturnAborted;
    } else if (status) {
        kprintf("EFIRT - [getVariable]: EFI returned 0x%llX", status);
        return EfiStatus2IOReturn(status);
    }

    return kIOReturnSuccess;
}

//---------------------------------------------------------------------------
// PDEFIRuntime::getNextVariableName
//---------------------------------------------------------------------------
IOReturn PDEFIRuntime::getNextVariableName(IOEFINativeUInteger *varNameLength,
                                           IOEFIString *varName,
                                           IOEFIGUID *vendorGUID)
{
    EFI_STATUS_TYPE status;
    kern_return_t pal_code;
    EFI_RUNTIME_SERVICES *rt = (EFI_RUNTIME_SERVICES *)gPEEFIRuntimeServices;

    pal_code = invokePalEfiCall(rt->GetNextVariableName,
                                (uint64_t)varNameLength,
                                (uint64_t)varName,
                                (uint64_t)vendorGUID,
                                (uint64_t)0,
                                (uint64_t)0,
                                &status);
    
    if (pal_code) {
        kprintf("EFIRT - [getNextVariableName]: PAL returned 0x%x", pal_code);
        return kIOReturnAborted;
    } else if (status) {
        kprintf("EFIRT - [getNextVariableName]: EFI returned 0x%llX", status);
        return EfiStatus2IOReturn(status);
    }

    return kIOReturnSuccess;
}

//---------------------------------------------------------------------------
// PDEFIRuntime::setVariable
//---------------------------------------------------------------------------
IOReturn PDEFIRuntime::setVariable(IOEFIString *varName,
                                   IOEFIGUID *vendorGUID,
                                   UInt32 attributes,
                                   IOEFINativeUInteger dataLength,
                                   void *data)
{
    EFI_STATUS_TYPE status;
    kern_return_t pal_code;
    EFI_RUNTIME_SERVICES *rt = (EFI_RUNTIME_SERVICES *)gPEEFIRuntimeServices;

    pal_code = invokePalEfiCall(rt->SetVariable,
                                (uint64_t)varName,
                                (uint64_t)vendorGUID,
                                (uint64_t)attributes,
                                (uint64_t)dataLength,
                                (uint64_t)data,
                                &status);
    
    if (pal_code) {
        kprintf("EFIRT - [setVariable]: PAL returned 0x%x", pal_code);
        return kIOReturnAborted;
    } else if (status) {
        kprintf("EFIRT - [setVariable]: EFI returned 0x%llX", status);
        return EfiStatus2IOReturn(status);
    }

    return kIOReturnSuccess;
}

//---------------------------------------------------------------------------
// PDEFIRuntime::resetSystem
//---------------------------------------------------------------------------
void PDEFIRuntime::resetSystem(IOEFIResetType type,
                               IOReturn status,
                               IOEFINativeUInteger dataLength,
                               void *data)
{
    EFI_STATUS_TYPE stat;
    kern_return_t pal_code;
    EFI_RUNTIME_SERVICES *rt = (EFI_RUNTIME_SERVICES *)gPEEFIRuntimeServices;

    pal_code = invokePalEfiCall(rt->SetVariable,
                                (uint64_t)type,
                                (uint64_t)IOReturn2EfiStatus(status),
                                (uint64_t)dataLength,
                                (uint64_t)data,
                                (uint64_t)0,
                                &stat);
    
    if (pal_code) {
        kprintf("EFIRT - [resetSystem]: PAL returned 0x%x", pal_code);
    }
}
