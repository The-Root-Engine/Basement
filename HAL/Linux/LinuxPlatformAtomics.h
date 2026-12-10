// Root Engine / Basement

#pragma once

#include "../../Aliases/Common.h"

struct FLinuxPlatformAtomics
{
    static int32 Increment(volatile int32* InValue) { return __atomic_add_fetch(InValue, 1, __ATOMIC_SEQ_CST); }
    static int32 Decrement(volatile int32* InValue) { return __atomic_sub_fetch(InValue, 1, __ATOMIC_SEQ_CST); }
    
    static int32 Exchange(volatile int32* OutDstValue, const int32 InExchange) { return __atomic_exchange_n(OutDstValue, InExchange, __ATOMIC_SEQ_CST); }
    
    static int32 CompareExchange(volatile int32* OutDstValue, const int32 InExchange, const int32 InComparand)
    {
        int32 Expected = InComparand;
        __atomic_compare_exchange_n(
            OutDstValue,
            &Expected,
            InExchange,
            false,
            __ATOMIC_SEQ_CST,
            __ATOMIC_SEQ_CST
        );
        return Expected;
    }
    
    static int32 LoadAcquire(const volatile int32* InSrcValue) { return __atomic_load_n(InSrcValue, __ATOMIC_ACQUIRE); }
    static void StoreRelease(volatile int32* OutDstValue, const int32 InValue) { __atomic_store_n(OutDstValue, InValue, __ATOMIC_RELEASE); }
};
