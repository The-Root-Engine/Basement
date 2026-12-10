// Root Engine / Basement

#pragma once

#include "../Aliases/Common.h"
#include "../HAL/PlatformThread.h"

struct FThreadMisc
{
    
public:
    static void InitializeAsMainThread() { MainThreadID = FPlatformThread::GetCurrentThreadID(); }
    static uint32 GetMainThreadID() { return MainThreadID; }
    static bool IsInMainThread() { return FPlatformThread::GetCurrentThreadID() == GetMainThreadID(); }

private:
    inline static uint32 MainThreadID = 0;
};
