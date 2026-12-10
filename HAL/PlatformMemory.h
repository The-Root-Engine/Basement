// Root Engine / Basement

#pragma once

#include "../Macros/Build.h"

#if RE_BUILD_WINDOWS
    #include "Windows/WindowsPlatformMemory.h"
    using FPlatformMemory = FWindowsPlatformMemory;
#endif

#if RE_BUILD_LINUX
    #include "Linux/LinuxPlatformMemory.h"
    using FPlatformMemory = FLinuxPlatformMemory;
#endif

#if RE_BUILD_WEB
    #include "Web/WebPlatformMemory.h"
    using FPlatformMemory = FWebPlatformMemory;
#endif
