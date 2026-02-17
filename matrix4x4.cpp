#include "matrix4x4.h"
#include <cstring>

Matrix4x4::Matrix4x4(){
    memset(&m[0][0], 0.0f, sizeof(m));
    m[0][0]=m[1][1]=m[2][2]=m[3][3]=1.0f;
}

Matrix4x4 Matrix4x4::multiply(Matrix4x4 &x){
    Matrix4x4 result;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            result.m[i][j] = 0;
            for (int k = 0; k < 4; ++k) {
                result.m[i][j] += this->m[i][k] * x.m[k][j];
            }
        }
    }
    return result;
}

Vector4H Matrix4x4::multiplyVector(Vector4H &v) {
    Vector4H result(
        m[0][0]*v.x + m[0][1]*v.y + m[0][2]*v.z + m[0][3]*v.a,
        m[1][0]*v.x + m[1][1]*v.y + m[1][2]*v.z + m[1][3]*v.a,
        m[2][0]*v.x + m[2][1]*v.y + m[2][2]*v.z + m[2][3]*v.a,
        m[3][0]*v.x + m[3][1]*v.y + m[3][2]*v.z + m[3][3]*v.a
        );
    return result;
}

void Matrix4x4::set_value(int x, int y, float value){
    this->m[x][y]=value;
}
