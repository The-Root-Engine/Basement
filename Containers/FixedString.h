// Root Engine / Basement

#pragma once

#include "../Basement.h"

template<uint32 InMaxSize, typename TCharType = char, typename TSizeType = uint32>
class TFixedString
{
    static_assert(InMaxSize > 0, "TFixedString: Max size must be greater than 0!");
    
public:
    constexpr TFixedString() : Count(0) { Data[0] = TCharType(0); }
    TFixedString(const TCharType* InStr) { CopyFrom(InStr); }
    ~TFixedString() = default;
    
    TFixedString(const TFixedString& InOther) noexcept : Count(InOther.Count)
    {
        memcpy(Data, InOther.Data, Count * sizeof(TCharType));
        Data[Count] = TCharType(0);
    }
    
    TFixedString& operator=(const TFixedString& InOther) noexcept
    {
        if(this == &InOther) return *this;
        
        Count = InOther.Count;
        memcpy(Data, InOther.Data, Count * sizeof(TCharType));
        Data[Count] = TCharType(0);
        
        return *this;
    }
    
    TFixedString(TFixedString&& InOther) noexcept : Count(InOther.Count)
    {
        memcpy(Data, InOther.Data, Count * sizeof(TCharType));
        Data[Count] = TCharType(0);
        
        InOther.Count = 0;
        InOther.Data[0] = TCharType(0);
    }
    
    TFixedString& operator=(TFixedString&& InOther) noexcept
    {
        if(this == &InOther) return *this;
        
        Count = InOther.Count;
        memcpy(Data, InOther.Data, Count * sizeof(TCharType));
        Data[Count] = TCharType(0);
        
        InOther.Count = 0;
        InOther.Data[0] = TCharType(0);
        
        return *this;
    }
    
    const TCharType* GetData() const { return Data; }
    const TCharType* operator*() const { return GetData(); }
    
    TCharType* GetData() { return Data; }
    TCharType* operator*() { return GetData(); }
    
    uint32 Len() const { return static_cast<uint32>(Count); }
    static constexpr uint32 GetCapacity() { return InMaxSize; }
    bool IsEmpty() const { return Count == 0; }
    
    bool operator!=(const TFixedString& InOther) const { return !(*this == InOther); }
    bool operator==(const TFixedString& InOther) const { return Count == InOther.Count && memcmp(Data, InOther.Data, Count * sizeof(TCharType)) == 0; }
    
    bool operator!=(const TCharType* InOtherStr) const { return !(*this == InOtherStr); }
    bool operator==(const TCharType* InOtherStr) const
    {
        if(!InOtherStr) return IsEmpty();
        
        TSizeType i = 0;
        while(Data[i] != TCharType(0) && InOtherStr[i] != TCharType(0))
        {
            if(Data[i] != InOtherStr[i]) return false;
            ++i;
        }
        
        return Data[i] == InOtherStr[i];
    }
    
    void Serialize(FArchive& Ar)
    {
        Ar ^ Count;
        for(uint32 i = 0; i < Count; ++i) Ar ^ Data[i];
    }

private:
    TCharType Data[InMaxSize];
    TSizeType Count;
    
    void CopyFrom(const TCharType* InStr)
    {
        if(!InStr || InStr[0] == TCharType(0))
        {
            Data[0] = TCharType(0);
            Count = 0;
            return;
        }
        
        TSizeType NewLength = 0;
        while(InStr[NewLength] != TCharType(0) && NewLength < (InMaxSize - 1))
        {
            Data[NewLength] = InStr[NewLength];
            ++NewLength;
        }
        
        Data[NewLength] = TCharType(0);
        Count = static_cast<TSizeType>(NewLength);
    }
};
