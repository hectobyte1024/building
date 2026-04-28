#ifndef AABB_H
#define AABB_H

#include "Vector3.h"

class AABB {
public:
    Vector3 min, max;

    AABB(const Vector3& min = Vector3(), const Vector3& max = Vector3())
        : min(min), max(max) {}

    bool contains(const Vector3& point) const {
        return point.x >= min.x && point.x <= max.x &&
               point.y >= min.y && point.y <= max.y &&
               point.z >= min.z && point.z <= max.z;
    }

    bool intersects(const AABB& other) const {
        return !(max.x < other.min.x || min.x > other.max.x ||
                 max.y < other.min.y || min.y > other.max.y ||
                 max.z < other.min.z || min.z > other.max.z);
    }

    Vector3 getCenter() const {
        return (min + max) * 0.5f;
    }

    Vector3 getSize() const {
        return max - min;
    }

    float getVolume() const {
        Vector3 size = getSize();
        return size.x * size.y * size.z;
    }
};

#endif // AABB_H
