// Root Engine / Basement

#pragma once

#include "../Macros/Build.h"

#if RE_BUILD_WINDOWS
    #include "Windows/WindowsPlatformMisc.h"
    using FPlatformMisc = FWindowsPlatformMisc;
#endif

// #if RE_BUILD_LINUX
//     #include "Linux/LinuxPlatformMisc.h"
//     using FPlatformMisc = FLinuxPlatformMisc;
// #endif

// #if RE_BUILD_WEB
//     #include "Web/WebPlatformMisc.h"
//     using FPlatformMisc = FWebPlatformMisc;
// #endif
