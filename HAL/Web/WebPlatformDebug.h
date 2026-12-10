// Root Engine / Basement

#pragma once

#include <cstdio>
#include <cstdarg>

#include <emscripten.h>

class FWebPlatformDebug
{
    
public:
    static void DebugBreak() { emscripten_debugger(); }
};
