// Root Engine / Basement

#pragma once

#include "../Aliases/Common.h"

template<typename T>
struct TVector3D 
{
    
public:
    T X;
    T Y;
    T Z;
    
    constexpr TVector3D() : X(0), Y(0), Z(0) {}
    explicit constexpr TVector3D(const T InF) : X(InF), Y(InF), Z(InF) {}
    explicit constexpr TVector3D(const T InX, const T InY, const T InZ) : X(InX), Y(InY), Z(InZ) {}
    template<typename U> constexpr TVector3D(const TVector3D<U>& InOther) : X(static_cast<T>(InOther.X)), Y(static_cast<T>(InOther.Y)), Z(static_cast<T>(InOther.Z)) {}
    
    constexpr TVector3D operator-() const { return TVector3D(-X, -Y, -Z); }
    constexpr TVector3D operator+(const TVector3D& InOther) const { return TVector3D(X + InOther.X, Y + InOther.Y, Z + InOther.Z); }
    constexpr TVector3D operator-(const TVector3D& InOther) const { return TVector3D(X - InOther.X, Y - InOther.Y, Z - InOther.Z); }
    constexpr TVector3D operator*(const TVector3D& InOther) const { return TVector3D(X * InOther.X, Y * InOther.Y, Z * InOther.Z); }
    constexpr TVector3D operator/(const TVector3D& InOther) const { return TVector3D(X / InOther.X, Y / InOther.Y, Z / InOther.Z); }
    
    constexpr TVector3D operator+(const T InScalar) const { return TVector3D(X + InScalar, Y + InScalar, Z + InScalar); }
    constexpr TVector3D operator-(const T InScalar) const { return TVector3D(X - InScalar, Y - InScalar, Z - InScalar); }
    constexpr TVector3D operator*(const T InScalar) const { return TVector3D(X * InScalar, Y * InScalar, Z * InScalar); }
    constexpr TVector3D operator/(const T InScalar) const { return TVector3D(X / InScalar, Y / InScalar, Z / InScalar); }
    
    constexpr TVector3D& operator+=(const TVector3D& InOther) { *this = *this + InOther; return *this; }
    constexpr TVector3D& operator-=(const TVector3D& InOther) { *this = *this - InOther; return *this; }
    constexpr TVector3D& operator*=(const TVector3D& InOther) { *this = *this * InOther; return *this; }
    constexpr TVector3D& operator/=(const TVector3D& InOther) { *this = *this / InOther; return *this; }
    
    constexpr TVector3D& operator+=(const T InScalar) { *this = *this + InScalar; return *this; }
    constexpr TVector3D& operator-=(const T InScalar) { *this = *this - InScalar; return *this; }
    constexpr TVector3D& operator*=(const T InScalar) { *this = *this * InScalar; return *this; }
    constexpr TVector3D& operator/=(const T InScalar) { *this = *this / InScalar; return *this; }
    
    static const TVector3D ZeroVector;
    static const TVector3D OneVector;
    
    static const TVector3D UpVector;
    static const TVector3D RightVector;
    static const TVector3D ForwardVector;
    static const TVector3D DownVector;
    static const TVector3D LeftVector;
    static const TVector3D BackwardVector;
};

template<typename T> inline constexpr TVector3D<T> TVector3D<T>::ZeroVector     = TVector3D( 0,  0,  0);
template<typename T> inline constexpr TVector3D<T> TVector3D<T>::OneVector      = TVector3D( 1,  1,  1);

template<typename T> inline constexpr TVector3D<T> TVector3D<T>::UpVector       = TVector3D( 0, 0, 1);
template<typename T> inline constexpr TVector3D<T> TVector3D<T>::RightVector    = TVector3D( 0, 1, 0);
template<typename T> inline constexpr TVector3D<T> TVector3D<T>::ForwardVector  = TVector3D( 1, 0, 0);
template<typename T> inline constexpr TVector3D<T> TVector3D<T>::DownVector     = TVector3D( 0, 0,-1);
template<typename T> inline constexpr TVector3D<T> TVector3D<T>::LeftVector     = TVector3D( 0,-1, 0);
template<typename T> inline constexpr TVector3D<T> TVector3D<T>::BackwardVector = TVector3D(-1, 0, 0);

using FVector3DInt8   = TVector3D<int8  >;
using FVector3DInt16  = TVector3D<int16 >;
using FVector3DInt32  = TVector3D<int32 >;
using FVector3DInt64  = TVector3D<int64 >;
using FVector3DUint8  = TVector3D<uint8 >;
using FVector3DUint16 = TVector3D<uint16>;
using FVector3DUint32 = TVector3D<uint32>;
using FVector3DUint64 = TVector3D<uint64>;
using FVector3DFloat  = TVector3D<float >;
using FVector3DDouble = TVector3D<double>;

using FVector3D = FVector3DFloat;

/*
float LengthSquared() const { return X*X + Y*Y + Z*Z; }
float Length() const;

static TVector3D Normalize(const TVector3D& V);
static TVector3D Cross(const TVector3D& A, const TVector3D& B);

TVector3D GetSafeNormal() const { float len = Length(); return (len > 1e-6f) ? *this * (1.0f / len) : TVector3D{0}; }
static float Dot(const TVector3D& A, const TVector3D& B);

FString ToString() const;

float TVector3D::Length() const
{
    return FMath::Sqrt(X*X + Y*Y);
}

TVector3D TVector3D::Normalize(const TVector3D& V)
{
    const float Len = FMath::Sqrt(V.X*V.X + V.Y*V.Y + V.Z*V.Z);
    return TVector3D(V.X/Len, V.Y/Len, V.Z/Len);
}

float TVector3D::Dot(const TVector3D& A, const TVector3D& B)
{
    return A.X * B.X + A.Y*B.Y + A.Z*B.Z;
}

TVector3D TVector3D::Cross(const TVector3D& A, const TVector3D& B)
{
    return TVector3D(
        A.Y * B.Z - A.Z * B.Y,
        A.Z * B.X - A.X * B.Z,
        A.X * B.Y - A.Y * B.X
    );
}

std::string TVector3D::ToString() const
{
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2);

    ss << "(X = " << std::setw(5) << X
      << ", Y = " << std::setw(5) << Y
      << ", Z = " << std::setw(5) << Z
      << ")";

    return ss.str();
}
*/
