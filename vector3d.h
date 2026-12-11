#ifndef VECTOR3D_H
#define VECTOR3D_H

#include <cmath>

struct Vector3D
{
    float x, y, z;

    Vector3D() : x(0), y(0), z(0) {}
    Vector3D(float x, float y, float z) : x(x), y(y), z(z) {}

    // Addition / Subtraction
    Vector3D operator+(const Vector3D& v) const { return Vector3D(x + v.x, y + v.y, z + v.z); }
    Vector3D operator-(const Vector3D& v) const { return Vector3D(x - v.x, y - v.y, z - v.z); }

    // Scalar multiply
    Vector3D operator*(float s) const { return Vector3D(x * s, y * s, z * s); }

    // Magnitude (length)
    float length() const { return sqrtf(x * x + y * y + z * z); }

    // Normalization (unit vector)
    Vector3D normalized() const
    {
        float len = length();
        if (len < 1e-6f) return Vector3D(0, 0, 0);
        return Vector3D(x / len, y / len, z / len);
    }
};

// Dot product: a.b = ax*bx + ay*by + az*bz
inline float dot(const Vector3D& a, const Vector3D& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Cross product: vector perpendicular to both a and b
inline Vector3D cross(const Vector3D& a, const Vector3D& b)
{
    return Vector3D(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

// Distance between two points
inline float distanceBetween(const Vector3D& a, const Vector3D& b)
{
    return (a - b).length();
}

// Angle between two vectors in degrees (uses dot product)
inline float angleBetween(const Vector3D& a, const Vector3D& b)
{
    float d = dot(a.normalized(), b.normalized());
    if (d > 1.0f) d = 1.0f;
    if (d < -1.0f) d = -1.0f;
    return acosf(d) * 180.0f / 3.14159265f;
}

#endif
