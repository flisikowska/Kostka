#ifndef VECTOR4H_H
#define VECTOR4H_H

class Vector4H {
public:
    float x;
    float y;
    float z;
    float a;
    Vector4H(float x, float y, float z, float a);
    Vector4H iloczynWektorowy(Vector4H& b);
    float iloczynSkalarny (Vector4H& b);
};

#endif
