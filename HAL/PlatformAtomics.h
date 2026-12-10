// Root Engine / Basement

#pragma once

#include "../Macros/Build.h"

#if RE_BUILD_WINDOWS
    #include "Windows/WindowsPlatformAtomics.h"
    using FPlatformAtomics = FWindowsPlatformAtomics;
#endif

#if RE_BUILD_LINUX
    #include "Linux/LinuxPlatformAtomics.h"
    using FPlatformAtomics = FLinuxPlatformAtomics;
#endif

#if RE_BUILD_WEB
    #include "Web/WebPlatformAtomics.h"
    using FPlatformAtomics = FWebPlatformAtomics;
#endif
