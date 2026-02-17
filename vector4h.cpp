#include "vector4h.h"

Vector4H::Vector4H(float x, float y, float z, float a) : x(x), y(y), z(z), a(a) {}

Vector4H Vector4H::iloczynWektorowy(Vector4H& b) {
    return Vector4H(
        this->y * b.z - b.y * this->z,
        b.x * this->z - this->x * b.z,
        this->x * b.y - b.x * this->y,
        1
        );
}

float Vector4H::iloczynSkalarny(Vector4H& b) {
    return this->x * b.x + this->y * b.y + this->z * b.z;
}
