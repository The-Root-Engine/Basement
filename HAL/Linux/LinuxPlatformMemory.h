// Root Engine / Basement

#pragma once

#include "../../Aliases/Common.h"

#include <unistd.h>
#include <sys/mman.h>
#include <cstdlib>
#include <cstdlib>
#include <cstring>
#include <sys/mman.h>
#include <malloc.h>

class FLinuxPlatformMemory
{
    
public:
    static void* HeapAllocate(const usize InSize, const uint32 InAlignment = 16)
    {
        if(InAlignment <= 16) return ::malloc(InSize);
        
        void* Ptr = nullptr;
        const usize Alignment = InAlignment < sizeof(void*) ? sizeof(void*) : InAlignment;
        if(::posix_memalign(&Ptr, Alignment, InSize) != 0) return nullptr;
        
        return Ptr;
    }
    
    static void* HeapReallocate(void* InPtr, const usize InNewSize, const uint32 InAlignment = 16)
    {
        if(InAlignment <= 16) return ::realloc(InPtr, InNewSize);
        
        void* NewPtr = HeapAllocate(InNewSize, InAlignment);
        if(InPtr && NewPtr)
        {
            const usize CopySize = ::malloc_usable_size(InPtr);
            std::memcpy(NewPtr, InPtr, CopySize < InNewSize ? CopySize : InNewSize);
            ::free(InPtr);
        }
        return NewPtr;
    }

    static void HeapFree(void* InPtr) { if(InPtr) ::free(InPtr); }
    
    static void* VirtualMemoryAllocate(const usize InSize)
    {
        void* Ptr = ::mmap(nullptr, InSize, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        return Ptr == MAP_FAILED ? nullptr : Ptr;
    }
    
    static void VirtualMemoryFree(void* InPtr, const usize InSize = 0) { if(InPtr && InSize > 0) ::munmap(InPtr, InSize); }
};
