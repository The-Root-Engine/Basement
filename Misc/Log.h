// Root Engine / Basement

#pragma once

#include "../Aliases/Common.h"
#include "../Structures/SourceLocation.h"
#include "../Containers/FixedString.h"
#include "../HAL/PlatformAtomics.h"

#include <cstdarg>

#define ROOT_ENGINE_BASEMENT_LOG_BUFFER_SIZE 256

#ifndef RE_LOG_ENABLED
#define RE_LOG_ENABLED RE_BUILD_DEBUG
#endif

#if RE_LOG_ENABLED
enum class ELogLevel : uint8
{
    Log     = 0,
    Warning = 1,
    Error   = 2,
    Fatal   = 3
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
#if defined(__RESHARPER__)
    [[jetbrains::format(printf, 2, 3)]]
#endif
    static void Log(const FSourceLocation& InSourceLocation, const char* InFormat, ...)
    {
        va_list Args;
        va_start(Args, InFormat);
        GLogBuffer::Push(ELogLevel::Log, InSourceLocation, InFormat, Args);
        va_end(Args);
    }
    
#if defined(__RESHARPER__)
    [[jetbrains::format(printf, 2, 3)]]
#endif
    static void Warning(const FSourceLocation& InSourceLocation, const char* InFormat, ...)
    {
        va_list Args;
        va_start(Args, InFormat);
        GLogBuffer::Push(ELogLevel::Warning, InSourceLocation, InFormat, Args);
        va_end(Args);
    }
    
#if defined(__RESHARPER__)
    [[jetbrains::format(printf, 2, 3)]]
#endif
    static void Error(const FSourceLocation& InSourceLocation, const char* InFormat, ...)
    {
        va_list Args;
        va_start(Args, InFormat);
        GLogBuffer::Push(ELogLevel::Error, InSourceLocation, InFormat, Args);
        va_end(Args);
    }
    
#if defined(__RESHARPER__)
    [[jetbrains::format(printf, 2, 3)]]
#endif
    static void Fatal(const FSourceLocation& InSourceLocation, const char* InFormat, ...)
    {
        va_list Args;
        va_start(Args, InFormat);
        GLogBuffer::Push(ELogLevel::Fatal, InSourceLocation, InFormat, Args);
        va_end(Args);
    }
};

#define RE_LOG_LOG(Format, ...) GLog::Log(FSourceLocation::Current(), Format, ##__VA_ARGS__)
#define RE_LOG_WARNING(Format, ...) GLog::Warning(FSourceLocation::Current(), Format, ##__VA_ARGS__)
#define RE_LOG_ERROR(Format, ...) GLog::Error(FSourceLocation::Current(), Format, ##__VA_ARGS__)
#define RE_LOG_FATAL(Format, ...) GLog::Fatal(FSourceLocation::Current(), Format, ##__VA_ARGS__)
#else
#define RE_LOG_LOG(Format, ...) do { } while(false)
#define RE_LOG_WARNING(Format, ...) do { } while(false)
#define RE_LOG_ERROR(Format, ...) do { } while(false)
#define RE_LOG_FATAL(Format, ...) do { } while(false)
#endif
