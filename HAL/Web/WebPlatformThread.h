// Root Engine / Basement

#pragma once

#include "../../Aliases/Common.h"
#include "../../Aliases/PlatformThread.h"
#include "../../HAL/PlatformDebug.h"
#include "../../Macros/Assertion.h"

#include <pthread.h>
#include <semaphore.h>
#include <sched.h>
#include <emscripten/threading.h>

struct FWebPlatformThread
{
    
public:
    FWebPlatformThread() : bIsValid(false) {}
    ~FWebPlatformThread() { if(bIsValid) Join(); }
    
    explicit FWebPlatformThread(const FPlatformThreadFunc InFunc, void* InUserData, const uint64 InAffinityMask = 0)
    {
        check(InFunc, "Thread InFunc is nullptr!");
        (void)InAffinityMask; // The browser itself distributes Web Workers across cores
        
        FThreadBootstrap* Bootstrap = new FThreadBootstrap{ InFunc, InUserData };
        const int32 Result = ::pthread_create(&Handle, nullptr, &WebThreadTrampoline, Bootstrap);
        check(Result == 0, "Failed to create Web Worker Thread!");
        bIsValid = true;
    }
    
    FWebPlatformThread(const FWebPlatformThread&) = delete;
    FWebPlatformThread& operator=(const FWebPlatformThread&) = delete;
    
    FWebPlatformThread(FWebPlatformThread&& InOther) noexcept
        : Handle(InOther.Handle)
        , bIsValid(InOther.bIsValid)
    {
        InOther.bIsValid = false;
    }
    
    FWebPlatformThread& operator=(FWebPlatformThread&& InOther) noexcept
    {
        if(this == &InOther) return *this;
        if(bIsValid) Join();
        
        Handle = InOther.Handle;
        bIsValid = InOther.bIsValid;
        InOther.bIsValid = false;
        return *this;
    }
    
    bool IsValid() const { return bIsValid; }
    
    void Join()
    {
        if(!IsValid()) return;
        
        ::pthread_join(Handle, nullptr);
        bIsValid = false;
    }
    
    void Detach()
    {
        if(!IsValid()) return;
        
        ::pthread_detach(Handle);
        bIsValid = false;
    }
    
    static uint32 GetCurrentThreadID() { return static_cast<uint32>(reinterpret_cast<uintptr_t>(::pthread_self())); }
    static void Yield() { ::sched_yield(); }
    static void Pause() { /* WASM does not have a hardware pause instruction like "_mm_pause()" */ }

private:
    pthread_t Handle = 0;
    bool bIsValid = false;
    
    struct FThreadBootstrap
    {
        FPlatformThreadFunc Func;
        void* UserData;
    };
    
    static void* WebThreadTrampoline(void* Param)
    {
        FThreadBootstrap* Bootstrap = static_cast<FThreadBootstrap*>(Param);
        const FPlatformThreadFunc Func = Bootstrap->Func;
        void* UserData = Bootstrap->UserData;
        delete Bootstrap;
        
        return reinterpret_cast<void*>(static_cast<uintptr_t>(Func(UserData)));
    }
};
