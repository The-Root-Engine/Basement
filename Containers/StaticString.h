// Root Engine / Basement

#pragma once

#include "../Basement.h"

template<uint32 InSize, typename TCharType = char>
class TStaticString
{
    static_assert(InSize > 0, "TStaticString: Max size must be greater than 0!");
    
public:
    constexpr TStaticString() { Data[0] = TCharType(0); }
    TStaticString(const TCharType* InStr) { CopyFrom(InStr); }
    ~TStaticString() = default;
    
    TStaticString(const TStaticString& InOther) noexcept
    {
        memcpy(Data, InOther.Data, InSize * sizeof(TCharType));
        Data[InSize - 1] = TCharType(0);
    }
    
    TStaticString& operator=(const TStaticString& InOther) noexcept
    {
        if(this == &InOther) return *this;
        
        memcpy(Data, InOther.Data, InSize * sizeof(TCharType));
        Data[InSize - 1] = TCharType(0);
        
        return *this;
    }
    
    TStaticString(TStaticString&& InOther) noexcept
    {
        memcpy(Data, InOther.Data, InSize * sizeof(TCharType));
        Data[InSize - 1] = TCharType(0);
        
        InOther.Data[0] = TCharType(0);
    }
    
    TStaticString& operator=(TStaticString&& InOther) noexcept
    {
        if(this == &InOther) return *this;
        
        memcpy(Data, InOther.Data, InSize * sizeof(TCharType));
        Data[InSize - 1] = TCharType(0);
        
        InOther.Data[0] = TCharType(0);
        
        return *this;
    }
    
    // uint32 Len() const { return static_cast<uint32>(Count); }
    const TCharType* GetData() const { return Data; }
    const TCharType* operator*() const { return GetData(); }
    static constexpr uint32 GetCapacity() { return InSize; }
    static constexpr bool IsEmpty() { return InSize == 0; }
    
    bool operator!=(const TStaticString& InOther) const { return !(*this == InOther); }
    bool operator==(const TStaticString& InOther) const { return memcmp(Data, InOther.Data, InSize * sizeof(TCharType)) == 0; }
    
    bool operator!=(const TCharType* InOtherStr) const { return !(*this == InOtherStr); }
    bool operator==(const TCharType* InOtherStr) const
    {
        if(!InOtherStr) return IsEmpty();
        
        uint32 i = 0;
        while(Data[i] != TCharType(0) && InOtherStr[i] != TCharType(0))
        {
            if(Data[i] != InOtherStr[i]) return false;
            ++i;
        }
        
        return Data[i] == InOtherStr[i];
    }
    
    void Serialize(FArchive& Ar)
    {
        for(uint32 i = 0; i < InSize; ++i) Ar ^ Data[i];
    }

private:
    TCharType Data[InSize];
    
    void CopyFrom(const TCharType* InStr)
    {
        if(!InStr || InStr[0] == TCharType(0))
        {
            Data[0] = TCharType(0);
            return;
        }
        
        uint32 NewLength = 0;
        while(InStr[NewLength] != TCharType(0) && NewLength < (InSize - 1))
        {
            Data[NewLength] = InStr[NewLength];
            ++NewLength;
        }
        
        Data[NewLength] = TCharType(0);
    }
};
