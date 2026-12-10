// Root Engine / Basement

#pragma once

#ifdef NDEBUG
    #define RE_BUILD_DEBUG   0
    #define RE_BUILD_RELEASE 1
#else
    #define RE_BUILD_DEBUG   1
    #define RE_BUILD_RELEASE 0
#endif

#if defined(_WIN32) || defined(_WIN64)
    #define RE_BUILD_WINDOWS 1
    #define RE_BUILD_LINUX   0
    #define RE_BUILD_WEB     0
#elif defined(__linux__)
    #define RE_BUILD_WINDOWS 0
    #define RE_BUILD_LINUX   1
    #define RE_BUILD_WEB     0
#elif defined(__EMSCRIPTEN__)
    #define RE_BUILD_WINDOWS 0
    #define RE_BUILD_LINUX   0
    #define RE_BUILD_WEB     1
#else
    #define RE_BUILD_WINDOWS 0
    #define RE_BUILD_LINUX   0
    #define RE_BUILD_WEB     0
#endif
