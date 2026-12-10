// Root Engine / Basement

#pragma once

#include "../Macros/Build.h"

#if RE_BUILD_WINDOWS
    #include "Windows/WindowsPlatformThread.h"
    using FPlatformThread = FWindowsPlatformThread;
#endif

#if RE_BUILD_LINUX
    #include "Linux/LinuxPlatformThread.h"
    using FPlatformThread = FLinuxPlatformThread;
#endif

#if RE_BUILD_WEB
    #include "Web/WebPlatformThread.h"
    using FPlatformThread = FWebPlatformThread;
#endif
