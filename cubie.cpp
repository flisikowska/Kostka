#include "cubie.h"

Cubie::Cubie() : gi(0), gj(0), gk(0) {
    for (int i = 0; i < 6; i++) faces[i] = nullptr;
}

Cubie::Cubie(int i, int j, int k) : gi(i), gj(j), gk(k) {
    for (int f = 0; f < 6; f++) faces[f] = nullptr;
}

bool Cubie::isInLayer(int axis, int layerIdx) const {
    if (axis == 0) return gi == layerIdx;
    if (axis == 1) return gj == layerIdx;
    return gk == layerIdx;
}

Matrix4x4 Cubie::buildTranslationMatrix(float offset) const {
    Matrix4x4 mat;
    mat.set_value(0, 3, gi * offset);
    mat.set_value(1, 3, gj * offset);
    mat.set_value(2, 3, gk * offset);
    return mat;
}

int Cubie::getPickValue(int faceIdx) const {
    return ((gi+1)*9 + (gj+1)*3 + (gk+1)) * 6 + faceIdx;
}
