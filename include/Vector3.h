#ifndef VECTOR3_H
#define VECTOR3_H

#include <cmath>
#include <iostream>

class Vector3 {
public:
    float x, y, z;

    Vector3(float x = 0.0f, float y = 0.0f, float z = 0.0f) : x(x), y(y), z(z) {}

    Vector3 operator+(const Vector3& v) const {
        return Vector3(x + v.x, y + v.y, z + v.z);
    }

    Vector3 operator-(const Vector3& v) const {
        return Vector3(x - v.x, y - v.y, z - v.z);
    }

    Vector3 operator*(float scalar) const {
        return Vector3(x * scalar, y * scalar, z * scalar);
    }

    float dot(const Vector3& v) const {
        return x * v.x + y * v.y + z * v.z;
    }

    Vector3 cross(const Vector3& v) const {
        return Vector3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
    }

    float magnitude() const {
        return std::sqrt(x * x + y * y + z * z);
    }

    float distance(const Vector3& v) const {
        return (*this - v).magnitude();
    }

    Vector3 normalize() const {
        float mag = magnitude();
        if (mag == 0.0f) return Vector3(0, 0, 0);
        return Vector3(x / mag, y / mag, z / mag);
    }

    void print() const {
        std::cout << "(" << x << ", " << y << ", " << z << ")";
    }
};

#endif // VECTOR3_H
