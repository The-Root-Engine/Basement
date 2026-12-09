// Root Engine / Basement

#pragma once

#include "../Aliases/Common.h"

template<typename T, uint32 N>
struct TStaticArray
{
	
public:
	constexpr TStaticArray() = default;
	
	template<typename... Args>
	constexpr TStaticArray(Args&&... InArgs) : Data{ T(InArgs)... }
	{
		static_assert(sizeof...(Args) == N, "TStaticArray: Wrong number of elements!");
	}
	
	/* */ T& operator[](const uint32 InIndex) /* */ { return Data[InIndex]; }
	const T& operator[](const uint32 InIndex) const { return Data[InIndex]; }
    
	/* */ T* GetData() /* */ { return Data; }
	const T* GetData() const { return Data; }
    
	/* */ T* First() /* */ { return Data[0]; }
	const T* First() const { return Data[0]; }
    
	/* */ T* Last() /* */  { return Data[N - 1]; }
	const T* Last() const  { return Data[N - 1]; }
	
	static constexpr uint32 Num() { return N; }
	
	T* begin() { return Data; }
	T* end()   { return Data + N; }
    
	const T* begin() const noexcept { return Data; }
	const T* end()   const noexcept { return Data + N; }
    
	const T* cbegin() const noexcept { return Data; }
	const T* cend()   const noexcept { return Data + N; }

private:
	T Data[N];
};
