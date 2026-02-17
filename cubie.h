#ifndef CUBIE_H
#define CUBIE_H

#include <QImage>
#include <matrix4x4.h>

class Cubie {
public:
    // Grid: -1, 0, 1
    int gi, gj, gk;

    QImage* faces[6];

    Cubie();
    Cubie(int i, int j, int k);

    // Sprawdzenie czy cubie należy do obracanego layera
    bool isInLayer(int axis, int layerIdx) const;

    // Macierz translacji
    Matrix4x4 buildTranslationMatrix(float offset) const;

    // Obliczenie id ściany (dla mouse hit detection)
    int getPickValue(int faceIdx) const;
};

#endif
