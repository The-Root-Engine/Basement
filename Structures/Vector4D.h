// Root Engine / Basement

#pragma once

#include "../Aliases/Common.h"

template<typename T>
struct TVector4D 
{
    
public:
    T X;
    T Y;
    T Z;
    T W;
    
    constexpr TVector4D() : X(0), Y(0), Z(0), W(0) {}
    explicit constexpr TVector4D(const T InF) : X(InF), Y(InF), Z(InF), W(InF) {}
    explicit constexpr TVector4D(const T InX, const T InY, const T InZ, const T InW) : X(InX), Y(InY), Z(InZ), W(InW) {}
    template<typename U> constexpr TVector4D(const TVector4D<U>& InOther) : X(static_cast<T>(InOther.X)), Y(static_cast<T>(InOther.Y)), Z(static_cast<T>(InOther.Z)), W(static_cast<T>(InOther.W)) {}
    
    constexpr TVector4D operator-() const { return TVector4D(-X, -Y, -Z, -W); }
    constexpr TVector4D operator+(const TVector4D& InOther) const { return TVector4D(X + InOther.X, Y + InOther.Y, Z + InOther.Z, W + InOther.W); }
    constexpr TVector4D operator-(const TVector4D& InOther) const { return TVector4D(X - InOther.X, Y - InOther.Y, Z - InOther.Z, W - InOther.W); }
    constexpr TVector4D operator*(const TVector4D& InOther) const { return TVector4D(X * InOther.X, Y * InOther.Y, Z * InOther.Z, W * InOther.W); }
    constexpr TVector4D operator/(const TVector4D& InOther) const { return TVector4D(X / InOther.X, Y / InOther.Y, Z / InOther.Z, W / InOther.W); }
    
    constexpr TVector4D operator+(const T InScalar) const { return TVector4D(X + InScalar, Y + InScalar, Z + InScalar, W + InScalar); }
    constexpr TVector4D operator-(const T InScalar) const { return TVector4D(X - InScalar, Y - InScalar, Z - InScalar, W - InScalar); }
    constexpr TVector4D operator*(const T InScalar) const { return TVector4D(X * InScalar, Y * InScalar, Z * InScalar, W * InScalar); }
    constexpr TVector4D operator/(const T InScalar) const { return TVector4D(X / InScalar, Y / InScalar, Z / InScalar, W / InScalar); }
    
    constexpr TVector4D& operator+=(const TVector4D& InOther) { *this = *this + InOther; return *this; }
    constexpr TVector4D& operator-=(const TVector4D& InOther) { *this = *this - InOther; return *this; }
    constexpr TVector4D& operator*=(const TVector4D& InOther) { *this = *this * InOther; return *this; }
    constexpr TVector4D& operator/=(const TVector4D& InOther) { *this = *this / InOther; return *this; }
    
    constexpr TVector4D& operator+=(const T InScalar) { *this = *this + InScalar; return *this; }
    constexpr TVector4D& operator-=(const T InScalar) { *this = *this - InScalar; return *this; }
    constexpr TVector4D& operator*=(const T InScalar) { *this = *this * InScalar; return *this; }
    constexpr TVector4D& operator/=(const T InScalar) { *this = *this / InScalar; return *this; }
    
    static const TVector4D ZeroVector;
    static const TVector4D OneVector;
};

template<typename T> inline constexpr TVector4D<T> TVector4D<T>::ZeroVector     = TVector4D( 0,  0,  0,  0);
template<typename T> inline constexpr TVector4D<T> TVector4D<T>::OneVector      = TVector4D( 1,  1,  1,  1);

using FVector4DInt8   = TVector4D<int8  >;
using FVector4DInt16  = TVector4D<int16 >;
using FVector4DInt32  = TVector4D<int32 >;
using FVector4DInt64  = TVector4D<int64 >;
using FVector4DUint8  = TVector4D<uint8 >;
using FVector4DUint16 = TVector4D<uint16>;
using FVector4DUint32 = TVector4D<uint32>;
using FVector4DUint64 = TVector4D<uint64>;
using FVector4DFloat  = TVector4D<float >;
using FVector4DDouble = TVector4D<double>;

using FVector4D = FVector4DFloat;

/*
float LengthSquared() const { return X*X + Y*Y + Z*Z + W*W; }
float Length() const;

TVector4D GetSafeNormal() const { float len = Length(); return (len > 1e-6f) ? *this * (1.0f / len) : TVector4D{0}; }
float Dot(const TVector4D& Other) const { return X * Other.X + Y * Other.Y + Z * Other.Z + W * Other.W; }

TVector4D XYZ() const { return TVector4D(X, Y, Z); }
TVector4D ToVector4D() const { return W == 0.f ? XYZ() : XYZ() / W; }

bool IsZero() const;

bool operator==(const TVector4D& Other) const;
bool operator!=(const TVector4D& Other) const { return !(*this == Other); }

float operator[](const uint8 InIndex) const
{
    switch(InIndex) 
    {
    default:
    case 0:  return X;
    case 1:  return Y;
    case 2:  return Z;
    case 3:  return W;
    }
}

float& operator[](const uint8 InIndex)
{
    switch(InIndex) 
    {
    default:
    case 0:  return X;
    case 1:  return Y;
    case 2:  return Z;
    case 3:  return W;
    }
}

float TVector4D::Length() const
{
    return FMath::Sqrt(LengthSquared());
}

inline bool TVector4D::IsZero() const
{
    return FMath::IsNearlyZero(X) &&
           FMath::IsNearlyZero(Y) &&
           FMath::IsNearlyZero(Z) &&
           FMath::IsNearlyZero(W);
}

inline bool TVector4D::operator==(const TVector4D& Other) const
{
    return FMath::IsNearlyEqual(X, Other.X) &&
           FMath::IsNearlyEqual(Y, Other.Y) &&
           FMath::IsNearlyEqual(Z, Other.Z) &&
           FMath::IsNearlyEqual(W, Other.W);
}
*/
