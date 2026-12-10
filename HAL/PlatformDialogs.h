// Root Engine / Basement

#pragma once

#include "../Macros/Build.h"

#if RE_BUILD_WINDOWS
    #include "Windows/WindowsPlatformDialogs.h"
    using FPlatformDialogs = FWindowsPlatformDialogs;
#endif

// #if RE_BUILD_LINUX
//     #include "Linux/LinuxPlatformDialogs.h"
//     using FPlatformDialogs = FLinuxPlatformDialogs;
// #endif

// #if RE_BUILD_WEB
//     #include "Web/WebPlatformDialogs.h"
//     using FPlatformDialogs = FWebPlatformDialogs;
// #endif
