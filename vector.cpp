#include "vector.h"


kali3D::Vector3D kali3D::Vector::add(Vector3D a, Vector3D b) {
    return {
        a.x + b.x,
        a.y + b.y,
        a.z + b.z
    };
}

kali3D::Vector3D kali3D::Vector::subtract(Vector3D a, Vector3D b) {
    return {
        a.x - b.x,
        a.y - b.y,
        a.z - b.z
    };
}

kali3D::Vector3D kali3D::Vector::multiply(Vector3D a, float scalar) {
    return {
        a.x * scalar,
        a.y * scalar,
        a.z * scalar
    };
}

float kali3D::Vector::magnitude(Vector3D v) {
    return std::sqrt(
        v.x * v.x +
        v.y * v.y +
        v.z * v.z
    );
}

kali3D::Vector3D kali3D::Vector::normalize(Vector3D v) {
    float length = magnitude(v);

    if (length == 0.0f) {
        return {0, 0, 0};
    }

    return {
        v.x / length,
        v.y / length,
        v.z / length
    };
}

float kali3D::Vector::dot(Vector3D a, Vector3D b) {
    return
        a.x * b.x +
        a.y * b.y +
        a.z * b.z;
}

kali3D::Vector3D kali3D::Vector::cross(Vector3D a, Vector3D b) {
    return {
        a.y * b.z - a.z * b.y,

        a.z * b.x - a.x * b.z,

        a.x * b.y - a.y * b.x
    };
}