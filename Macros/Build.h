// Root Engine / Basement

#pragma once

#ifdef NDEBUG
    #define RE_BUILD_DEBUG   0
    #define RE_BUILD_RELEASE 1
#else
    #define RE_BUILD_DEBUG   1
    #define RE_BUILD_RELEASE 0
#endif
