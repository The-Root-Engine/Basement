// Root Engine / Basement

#pragma once

#include "../../Aliases/Common.h"
#include "../../Aliases/PlatformThread.h"
#include "../../HAL/PlatformDebug.h"
#include "../../Macros/Assertion.h"

#include <windows.h>

struct FWindowsPlatformThread
{
    
public:
    FWindowsPlatformThread() : Handle(nullptr) {}
    ~FWindowsPlatformThread() { if(Handle != nullptr) Join(); }
    
    explicit FWindowsPlatformThread(const FPlatformThreadFunc InFunc, void* InUserData, const uint64 InAffinityMask = 0)
    {
        check(InFunc, "Thread InFunc is nullptr!");
        
        FThreadBootstrap Bootstrap;
        Bootstrap.Func = InFunc;
        Bootstrap.UserData = InUserData;
        Bootstrap.ReadyEvent = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
        
        DWORD ThreadID = 0;
        Handle = ::CreateThread(nullptr, 0, &WinThreadTrampoline, &Bootstrap, CREATE_SUSPENDED, &ThreadID);
        check(Handle, "Failed to create Thread!");
        // if(!Handle) { ::CloseHandle(Bootstrap.ReadyEvent); return {}; }
        
        if(InAffinityMask != 0) { ::SetThreadAffinityMask(Handle, static_cast<DWORD_PTR>(InAffinityMask)); }
        
        ::ResumeThread(Handle);
        ::WaitForSingleObject(Bootstrap.ReadyEvent, INFINITE);
        ::CloseHandle(Bootstrap.ReadyEvent);
    }
    
    FWindowsPlatformThread(const FWindowsPlatformThread&) = delete;
    FWindowsPlatformThread& operator=(const FWindowsPlatformThread&) = delete;
    
    FWindowsPlatformThread(FWindowsPlatformThread&& InOther) noexcept : Handle(InOther.Handle) { InOther.Handle = nullptr; }
    
    FWindowsPlatformThread& operator=(FWindowsPlatformThread&& InOther) noexcept
    {
        if(this == &InOther) return *this;
        if(Handle != nullptr) Join();
        
        Handle = InOther.Handle;
        InOther.Handle = nullptr;
        return *this;
    }
    
    bool IsValid() const { return Handle != nullptr; }
    
    void Join()
    {
        if(!IsValid()) return;
        
        ::WaitForSingleObject(Handle, INFINITE);
        ::CloseHandle(Handle);
        Handle = nullptr;
    }
    
    void Detach()
    {
        if(!IsValid()) return;
        
        ::CloseHandle(Handle);
        Handle = nullptr;
    }
    
    static uint32 GetCurrentThreadID() { return static_cast<uint32>(::GetCurrentThreadId()); }
    
    static void InitializeMainThread() { MainThreadID = GetCurrentThreadID(); }
    static uint32 GetMainThreadID() { return MainThreadID; }
    static bool IsInMainThread() { return GetCurrentThreadID() == MainThreadID; }

private:
    HANDLE Handle = nullptr;
    inline static uint32 MainThreadID = 0;
    
    struct FThreadBootstrap
    {
        FPlatformThreadFunc Func;
        void* UserData;
        HANDLE ReadyEvent;
    };
    
    static DWORD WINAPI WinThreadTrampoline(const LPVOID Param)
    {
        const FThreadBootstrap* Bootstrap = static_cast<FThreadBootstrap*>(Param);
        const FPlatformThreadFunc Func = Bootstrap->Func;
        void* UserData = Bootstrap->UserData;
        
        ::SetEvent(Bootstrap->ReadyEvent);
        
        return static_cast<DWORD>(Func(UserData));
    }
};
