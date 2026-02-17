#ifndef MATRIX4X4_H
#define MATRIX4X4_H
#include <vector4h.h>

class Matrix4x4 {
public:
    float m[4][4];
    Matrix4x4();
    Matrix4x4 multiply(Matrix4x4&);
    Vector4H multiplyVector(Vector4H &v);
    void set_value(int,int,float);
};

#endif
