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

#ifndef _IOKIT_EFI_IOEFIRUNTIMESUPPORT_H_
#define _IOKIT_EFI_IOEFIRUNTIMESUPPORT_H_

#include <IOKit/IOService.h>
#include <IOKit/efi/IOEFITypes.h>

/*!
 * @class IOEFIRuntimeSupport
 * An abstract interface into the EFI Runtime Services table.
 */
class IOEFIRuntimeSupport : public IOService {
    OSDeclareAbstractStructors(IOEFIRuntimeSupport);
    
public:
    virtual IOReturn getTime(IOEFITime *time, IOEFITimeCapabilities *capabilities) = 0;
    virtual IOReturn setTime(IOEFITime *time) = 0;
    virtual IOReturn getVariable(IOEFIString *name, IOEFIGUID *guid, UInt32 *attributes, IOEFINativeUInteger *dataSize, void *data) = 0;
    virtual IOReturn getNextVariableName(IOEFINativeUInteger *varNameLength, IOEFIString *varName, IOEFIGUID *vendorGUID) = 0;
    virtual IOReturn setVariable(IOEFIString *varName, IOEFIGUID *vendorGUID, UInt32 attributes, IOEFINativeUInteger dataLength, void *data) = 0;
    virtual void resetSystem(IOEFIResetType type, IOReturn status, IOEFINativeUInteger dataLength, void *data) = 0;
};

#endif /* _IOKIT_EFI_IOEFIRUNTIMESUPPORT_H_ */
