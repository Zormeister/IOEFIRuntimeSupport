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

#ifndef _PDEFIRUNTIME_H_
#define _PDEFIRUNTIME_H_

#include <IOKit/efi/IOEFIRuntimeSupport.h>

#if __LP64__
#define EFI_STATUS_TYPE uint64_t
#define EFI_FPTR_TYPE uint64_t
#define EFI_RUNTIME_SERVICES EFI_RUNTIME_SERVICES_64
#else
#define EFI_STATUS_TYPE uint32_t
#define EFI_FPTR_TYPE uint32_t
#define EFI_RUNTIME_SERVICES EFI_RUNTIME_SERVICES_32
#endif

class PDEFIRuntime : public IOEFIRuntimeSupport {
    OSDeclareDefaultStructors(PDEFIRuntime);
    
public:
    virtual bool init() override;
    virtual void free() override;

    virtual bool start(IOService *provider) override;
    virtual void stop(IOService *provider) override;
    
    virtual IOReturn getTime(IOEFITime *time, IOEFITimeCapabilities *capabilities) override;
    virtual IOReturn setTime(IOEFITime *time) override;
    virtual IOReturn getVariable(IOEFIString *name, IOEFIGUID *guid, UInt32 *attributes, IOEFINativeUInteger *dataLength, void *data) override;
    virtual IOReturn getNextVariableName(IOEFINativeUInteger *varNameLength, IOEFIString *varName, IOEFIGUID *vendorGUID) override;
    virtual IOReturn setVariable(IOEFIString *varName, IOEFIGUID *vendorGUID, UInt32 attributes, IOEFINativeUInteger dataLength, void *data) override;
    virtual void resetSystem(IOEFIResetType type, IOReturn status, IOEFINativeUInteger dataLength, void *data) override;

private:
    kern_return_t invokePalEfiCall(EFI_FPTR_TYPE function, uint64_t rcx, uint64_t rdx, uint64_t r8, uint64_t r9, uint64_t arg5, EFI_STATUS_TYPE *status);
    
private:
    void *fStackPool;
    size_t fStackPoolSize;
};

#endif /* _PDEFIRUNTIME_H_ */
