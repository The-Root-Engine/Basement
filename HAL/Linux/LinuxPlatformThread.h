// Root Engine / Basement

#pragma once

#include "../../Aliases/Common.h"
#include "../../Aliases/PlatformThread.h"
#include "../../HAL/PlatformDebug.h"
#include "../../Macros/Assertion.h"

#include <pthread.h>
#include <semaphore.h>
#include <sched.h>
#include <unistd.h>
#include <sys/syscall.h>

#if defined(__x86_64__) || defined(__i386__)
    #include <emmintrin.h>
#endif

struct FLinuxPlatformThread
{
    
public:
    FLinuxPlatformThread() : bIsValid(false) {}
    ~FLinuxPlatformThread() { if (bIsValid) Join(); }
    
    explicit FLinuxPlatformThread(const FPlatformThreadFunc InFunc, void* InUserData, const uint64 InAffinityMask = 0)
    {
        check(InFunc, "Thread InFunc is nullptr!");

        FThreadBootstrap Bootstrap;
        Bootstrap.Func = InFunc;
        Bootstrap.UserData = InUserData;
        ::sem_init(&Bootstrap.ReadySem, 0, 0);

        pthread_attr_t Attr;
        ::pthread_attr_init(&Attr);

        if(InAffinityMask != 0)
        {
            cpu_set_t CpuSet;
            CPU_ZERO(&CpuSet);
            for (uint32 CoreIdx = 0; CoreIdx < 64; ++CoreIdx)
            {
                if(InAffinityMask & (1ULL << CoreIdx))
                {
                    CPU_SET(CoreIdx, &CpuSet);
                }
            }
            ::pthread_attr_setaffinity_np(&Attr, sizeof(cpu_set_t), &CpuSet);
        }

        const int32 Result = ::pthread_create(&Handle, &Attr, &LinuxThreadTrampoline, &Bootstrap);
        ::pthread_attr_destroy(&Attr);

        check(Result == 0, "Failed to create Thread!");
        bIsValid = true;

        ::sem_wait(&Bootstrap.ReadySem);
        ::sem_destroy(&Bootstrap.ReadySem);
    }
    
    FLinuxPlatformThread(const FLinuxPlatformThread&) = delete;
    FLinuxPlatformThread& operator=(const FLinuxPlatformThread&) = delete;
    
    FLinuxPlatformThread(FLinuxPlatformThread&& InOther) noexcept
        : Handle(InOther.Handle)
        , bIsValid(InOther.bIsValid)
    {
        InOther.bIsValid = false;
    }
    
    FLinuxPlatformThread& operator=(FLinuxPlatformThread&& InOther) noexcept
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
    
    static uint32 GetCurrentThreadID() { return static_cast<uint32>(::syscall(SYS_gettid)); }
    static void Yield() { ::sched_yield(); }
    static void Pause()
    {
#if defined(__x86_64__) || defined(__i386__)
        _mm_pause();
#elif defined(__aarch64__) || defined(__arm__)
        __asm__ __volatile__("yield" ::: "memory");
#endif
    }

private:
    pthread_t Handle = 0;
    bool bIsValid = false;
    
    struct FThreadBootstrap
    {
        FPlatformThreadFunc Func;
        void* UserData;
        sem_t ReadySem;
    };
    
    static void* LinuxThreadTrampoline(void* Param)
    {
        const FThreadBootstrap* Bootstrap = static_cast<FThreadBootstrap*>(Param);
        const FPlatformThreadFunc Func = Bootstrap->Func;
        void* UserData = Bootstrap->UserData;

        ::sem_post(&const_cast<FThreadBootstrap*>(Bootstrap)->ReadySem);

        return reinterpret_cast<void*>(static_cast<uintptr_t>(Func(UserData)));
    }
};
