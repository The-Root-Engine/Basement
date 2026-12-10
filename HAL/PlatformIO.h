// Root Engine / Basement

#pragma once

#include "../Macros/Build.h"

#if RE_BUILD_WINDOWS
    #include "Windows/WindowsPlatformIO.h"
    using FPlatformIO = FWindowsPlatformIO;
#endif

// #if RE_BUILD_LINUX
//     #include "Linux/LinuxPlatformIO.h"
//     using FPlatformIO = FLinuxPlatformIO;
// #endif

#if RE_BUILD_WEB
    #include "Web/WebPlatformIO.h"
    using FPlatformIO = FWebPlatformIO;
#endif
