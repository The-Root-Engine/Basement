// Root Engine / Basement

#pragma once

#include "../Aliases/Common.h"
#include "../HAL/PlatformThread.h"
#include "../HAL/PlatformAtomics.h"

template <typename TDerived>
struct FThread
{
    
public:
    FThread() = default;
    ~FThread() { StopAndWait(); }
    
    FThread(const FThread&) = delete;
    FThread& operator=(const FThread&) = delete;
    
    FThread(FThread&&) = delete;
    FThread& operator=(FThread&&) = delete;
    
    void Start()
    {
        if(PlatformThread.IsValid()) return;
        FPlatformAtomics::StoreRelease(&bShouldStop, 0);
        PlatformThread = FPlatformThread(&FThread::ThreadEntryPoint, this);
    }
    
    void Stop() { FPlatformAtomics::StoreRelease(&bShouldStop, 1); }
    void Wait() { if(!PlatformThread.IsValid()) return; PlatformThread.Join(); }
    void StopAndWait() { if(!PlatformThread.IsValid()) return; Stop(); Wait(); }
    
    bool IsRunning() const { return PlatformThread.IsValid() && FPlatformAtomics::LoadAcquire(&bShouldStop) == 0; }

private:
    static uint32 ThreadEntryPoint(void* InUserData)
    {
        TDerived* Self = static_cast<TDerived*>(InUserData);
        
        if(!Self->Initialize()) return 1;
        
        while(FPlatformAtomics::LoadAcquire(&Self->bShouldStop) == 0)
            if(!Self->Tick()) break;
        
        Self->Deinitialize();
        return 0;
    }

private:
    FPlatformThread PlatformThread;
    volatile int32 bShouldStop = 0;
};
