// Root Engine / Basement

#pragma once

#include "../Macros/Build.h"

#if RE_BUILD_WINDOWS
    #include "Windows/WindowsPlatformDebug.h"
    using FPlatformDebug = FWindowsPlatformDebug;
#endif

#if RE_BUILD_LINUX
    #include "Linux/LinuxPlatformDebug.h"
    using FPlatformDebug = FLinuxPlatformDebug;
#endif

#if RE_BUILD_WEB
    #include "Web/WebPlatformDebug.h"
    using FPlatformDebug = FWebPlatformDebug;
#endif
