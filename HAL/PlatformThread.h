// Root Engine / Basement

#pragma once

#if defined(_WIN32) || defined(_WIN64)
    #include "Windows/WindowsPlatformThread.h"
    using FPlatformThread = FWindowsPlatformThread;
#else
    #include "Web/WebPlatformThread.h"
    using FPlatformThread = FWebPlatformThread;
#endif
