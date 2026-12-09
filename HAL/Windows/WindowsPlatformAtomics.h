// Root Engine / Basement

#pragma once

#include "../../Aliases/Common.h"

#include <windows.h>

struct FWindowsPlatformAtomics
{
    static int32 Increment(volatile int32* InValue) { return static_cast<int32>(_InterlockedIncrement(reinterpret_cast<volatile long*>(InValue))); }
    static int32 Decrement(volatile int32* InValue) { return static_cast<int32>(_InterlockedDecrement(reinterpret_cast<volatile long*>(InValue))); }
    
    static int32 Exchange(volatile int32* OutDstValue, const int32 InExchange)
    {
        return static_cast<int32>(_InterlockedExchange(
            reinterpret_cast<volatile long*>(OutDstValue),
            static_cast<long>(InExchange)
        ));
    }
    
    static int32 CompareExchange(volatile int32* OutDstValue, const int32 InExchange, const int32 InComparand)
    {
        return static_cast<int32>(_InterlockedCompareExchange(
            reinterpret_cast<volatile long*>(OutDstValue),
            static_cast<long>(InExchange),
            static_cast<long>(InComparand)
        ));
    }
    
    static int32 LoadAcquire(const volatile int32* InSrcValue)
    {
        const int32 Value = *InSrcValue;
        _ReadWriteBarrier();
        return Value;
    }
    
    static void StoreRelease(volatile int32* OutDstValue, const int32 InValue)
    {
        _ReadWriteBarrier();
        *OutDstValue = InValue;
    }
};
