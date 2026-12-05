// Root Engine / Basement

#pragma once

#include "../Aliases/Common.h"
#include "../Structures/SourceLocation.h"
#include "../Containers/FixedString.h"
#include "../HAL/PlatformAtomics.h"

#include <cstdarg>

#define ROOT_ENGINE_BASEMENT_LOG_BUFFER_SIZE 256

enum class ELogLevel : uint8
{
    Log     = 0,
    Warning = 1,
    Error   = 2,
    Fatal   = 3,
    
    MAX
};

struct FLogString
{
    const char* Message;
    FSourceLocation SourceLocation;
    
    constexpr FLogString(const char* InStr, const FSourceLocation& InSourceLocation = FSourceLocation::Current()) noexcept
        : Message(InStr), SourceLocation(InSourceLocation) {}
};

struct alignas(64) FLogBufferCard
{
    uint32 ThreadID;
    ELogLevel LogLevel;
    FSourceLocation SourceLocation;
    uint64 Timestamp;
    TFixedString<1044> Message;
};
static_assert(sizeof(FLogBufferCard) == 1088, "FLogEntry must be exactly 17 cache lines");

struct GLogBuffer
{
    
public:
    static_assert((ROOT_ENGINE_BASEMENT_LOG_BUFFER_SIZE & (ROOT_ENGINE_BASEMENT_LOG_BUFFER_SIZE - 1)) == 0, "Buffer size must be a power of 2!");
    
    static constexpr int32 Capacity = ROOT_ENGINE_BASEMENT_LOG_BUFFER_SIZE;
    static constexpr int32 Mask = Capacity - 1;
    
    alignas(64) static inline volatile int32 WriteIndex = 0;
    alignas(64) static inline volatile int32 ReadyIndex = 0;
    
    static inline FLogBufferCard Cards[Capacity];
    
    static void Push(const ELogLevel InLevel, const FSourceLocation& InSourceLocation, const char* InFormat, const va_list InArgs)
    {
        const int32 Index = FPlatformAtomics::Increment(&WriteIndex) - 1;
        FLogBufferCard& Card = Cards[Index & Mask];
        
        Card.LogLevel = InLevel;
        Card.SourceLocation = InSourceLocation;
        Card.ThreadID = GetCurrentThreadId();
        Card.Timestamp = GetTickCount64();
        
        if(vsnprintf(Card.Message.GetData(), Card.Message.GetCapacity(), InFormat, InArgs) < 0)  // NOLINT(clang-diagnostic-format-nonliteral, readability-static-accessed-through-instance)
            Card.Message.GetData()[0] = '\0';
        
        FPlatformAtomics::Increment(&ReadyIndex);
    }
};

struct GLog
{
    
public:
    static constexpr ELogLevel MinLogLevel = ELogLevel::Log;
    
#if defined(__RESHARPER__)
    [[jetbrains::format(printf, 1, 2)]]
#endif
    static void Log(FLogString InLogString, ...)
    {
        if constexpr (ELogLevel::Log < MinLogLevel) return;
        
        va_list Args;
        va_start(Args, InLogString);
        GLogBuffer::Push(ELogLevel::Log, InLogString.SourceLocation, InLogString.Message, Args);
        va_end(Args);
    }
    
#if defined(__RESHARPER__)
    [[jetbrains::format(printf, 1, 2)]]
#endif
    static void Warning(FLogString InLogString, ...)
    {
        if constexpr (ELogLevel::Warning < MinLogLevel) return;
        
        va_list Args;
        va_start(Args, InLogString);
        GLogBuffer::Push(ELogLevel::Warning, InLogString.SourceLocation, InLogString.Message, Args);
        va_end(Args);
    }
    
#if defined(__RESHARPER__)
    [[jetbrains::format(printf, 1, 2)]]
#endif
    static void Error(FLogString InLogString, ...)
    {
        if constexpr (ELogLevel::Error < MinLogLevel) return;
        
        va_list Args;
        va_start(Args, InLogString);
        GLogBuffer::Push(ELogLevel::Error, InLogString.SourceLocation, InLogString.Message, Args);
        va_end(Args);
    }
    
#if defined(__RESHARPER__)
    [[jetbrains::format(printf, 1, 2)]]
#endif
    static void Fatal(FLogString InLogString, ...)
    {
        if constexpr (ELogLevel::Fatal < MinLogLevel) return;
        
        va_list Args;
        va_start(Args, InLogString);
        GLogBuffer::Push(ELogLevel::Fatal, InLogString.SourceLocation, InLogString.Message, Args);
        va_end(Args);
    }
};
