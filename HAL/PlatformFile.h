// Root Engine / Basement

#pragma once

#include "../Macros/Build.h"

#if RE_BUILD_WINDOWS
    #include "Windows/WindowsPlatformFile.h"
    using FPlatformFile = FWindowsPlatformFile;
#endif

// #if RE_BUILD_LINUX
//     #include "Linux/LinuxPlatformFile.h"
//     using FPlatformFile = FLinuxPlatformFile;
// #endif

#if RE_BUILD_WEB
    #include "Web/WebPlatformFile.h"
    using FPlatformFile = FWebPlatformFile;
#endif
