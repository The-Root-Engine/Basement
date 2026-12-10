// Root Engine / Basement

#pragma once

#include "../../Structures/Platform.h"

#include <csignal>
#include <unistd.h>
#include <sys/wait.h>
#include <pthread.h>

class FLinuxPlatformDebug
{
    
public:
    static void Initialize()
    {
        
    }
    
    static inline void DebugBreak() { ::raise(SIGTRAP); }
    
    static void Crash(const char* InCrashMessage)
    {
        
    }
};
