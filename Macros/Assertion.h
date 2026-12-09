// Root Engine / Basement

#pragma once

#include "Build.h"

#if RE_BUILD_DEBUG
#define check(LikelyExpression, Format, ...) \
    do { \
        if(!(LikelyExpression)) /*[[unlikely]]*/ \
        { \
            FPlatformDebug::Printf("[Root Engine] Assertion failed: \"" #LikelyExpression "\" Message: \"" Format "\"\n", ##__VA_ARGS__); \
            FPlatformDebug::DebugBreak(); \
        } \
    } while(false)
#else
#define check(LikelyExpression, ...) do { (void)(LikelyExpression); } while(false)
#endif
