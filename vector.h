#ifndef KALI3D_VECTOR_H
#define KALI3D_VECTOR_H

#include "Base.h"
#include "cmath"

namespace kali3D {

    class Vector {

    public:

        Vector3D add(Vector3D a, Vector3D b);

        Vector3D subtract(Vector3D a, Vector3D b);

        Vector3D multiply(Vector3D v, float scalar);

        float magnitude(Vector3D v);

        Vector3D normalize(Vector3D v);

        float dot(Vector3D a, Vector3D b);

        Vector3D cross(Vector3D a, Vector3D b);

    };
}

#endif