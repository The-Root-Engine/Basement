// Root Engine / Basement

#pragma once

#if defined(_WIN32) || defined(_WIN64)
    #include "Windows/WindowsPlatformAtomics.h"
    using FPlatformAtomics = FWindowsPlatformAtomics;
#endif
