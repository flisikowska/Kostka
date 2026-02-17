#include "mainwindow.h"
#include "matrix4x4.h"
#include "vector4h.h"
#include "triangle.h"
#include "cubie.h"
#include <QVBoxLayout>
#include <QLineEdit>
#include <cmath>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Projekt");
    resize(1000,650);

    szer = 600;
    wys = 600;
    poczX = 25;
    poczY = 25;

    orangeTexture = new QImage(QImage("/home/mynka/Downloads/Projekt/images/orange.png").scaled(szer,wys).convertToFormat(QImage::Format_RGB32));
    yellowTexture = new QImage(QImage("/home/mynka/Downloads/Projekt/images/yellow2.jpg").scaled(szer,wys).convertToFormat(QImage::Format_RGB32));
    greenTexture = new QImage(QImage("/home/mynka/Downloads/Projekt/images/green.jpg").scaled(szer,wys).convertToFormat(QImage::Format_RGB32));
    redTexture = new QImage(QImage("/home/mynka/Downloads/Projekt/images/red.jpeg").scaled(szer,wys).convertToFormat(QImage::Format_RGB32));
    whiteTexture = new QImage(QImage("/home/mynka/Downloads/Projekt/images/white.jpg").scaled(szer,wys).convertToFormat(QImage::Format_RGB32));
    blueTexture = new QImage(QImage("/home/mynka/Downloads/Projekt/images/blue.png").scaled(szer,wys).convertToFormat(QImage::Format_RGB32));
    blackTexture = new QImage(szer,wys,QImage::Format_RGB32);
    fill_img_with_color(blackTexture,0,0,0);

    isDragging = false;
    dragAxisDetermined = false;
    dragAngle = 0;
    currentPickValue = -1;

    img = new QImage(szer,wys,QImage::Format_RGB32);

    // pick buffer for mouse clicks, z-buffer for depth
    pickBuf.assign(szer * wys, -1);
    zBuf.assign(szer * wys, 1e30f);

    rotationX=345.0f;
    rotationY=20.0f;
    rotationZ=0;

    float R = 50.0f;

    cubeVertices = {
        Vector4H(-R, -R, -R, 1), Vector4H(R, -R, -R, 1),
        Vector4H(R, R, -R, 1),   Vector4H(-R, R, -R, 1),
        Vector4H(-R, -R, R, 1),  Vector4H(R, -R, R, 1),
        Vector4H(R, R, R, 1),    Vector4H(-R, R, R, 1)
    };

    cubeWalls ={{3,2,1,0}, {2,6,5,1}, {6,7,4,5}, {7,3,0,4}, {0,1,5,4}, {7,6,2,3}};

    initCubieTextures();

    group = new QGroupBox("Opcje",this);
    group->setGeometry(QRect(poczX+szer+poczX,poczY,1000-szer-2*poczX,poczY+550));

    boxLayout = new QVBoxLayout;

    exitButton = new QPushButton("Wyjście");
    boxLayout->addWidget(exitButton);
    boxLayout->addSpacing(30);
    connect(exitButton,SIGNAL(clicked()),qApp,SLOT(quit()));

    resetButton = new QPushButton("Reset");
    boxLayout->addWidget(resetButton);
    boxLayout->addSpacing(60);
    connect(resetButton,SIGNAL(clicked()),this,SLOT(reset_transformations()));

    // Rotation X slider
    rotateXLabel= new QLabel("Rotate X");
    boxLayout->addWidget(rotateXLabel);

    rotateXSlider= new QSlider(Qt::Horizontal);
    rotateXSlider->setRange(0, 360);
    rotateXSlider->setValue(345);
    boxLayout-> addWidget(rotateXSlider);
    boxLayout->addSpacing(60);

    // Rotation Y slider
    rotateYLabel= new QLabel("Rotate Y");
    boxLayout->addWidget(rotateYLabel);

    rotateYSlider= new QSlider(Qt::Horizontal);
    rotateYSlider->setRange(0, 360);
    rotateYSlider->setValue(20);
    boxLayout-> addWidget(rotateYSlider);
    boxLayout->addSpacing(60);

    // Rotation Z slider
    rotateZLabel= new QLabel("Rotate Z");
    boxLayout->addWidget(rotateZLabel);

    rotateZSlider= new QSlider(Qt::Horizontal);
    rotateZSlider->setRange(0, 360);
    rotateZSlider->setValue(0);
    boxLayout-> addWidget(rotateZSlider);
    boxLayout->addSpacing(60);

    connect(rotateXSlider, &QSlider::valueChanged, this, [=](int i){
        rotationX=i;
        apply_transformations();
    });

    connect(rotateYSlider, &QSlider::valueChanged, this, [=](int i){
        rotationY=i;
        apply_transformations();
    });

    connect(rotateZSlider, &QSlider::valueChanged, this, [=](int i){
        rotationZ=i;
        apply_transformations();
    });

    group->setLayout(boxLayout);

    apply_transformations();
}

MainWindow::~MainWindow(){
    delete img;
}

Cubie& MainWindow::getCubie(int i, int j, int k) {
    return cubies[i+1][j+1][k+1];
}

void MainWindow::initCubieTextures() {
    for (int i = -1; i <= 1; ++i){
        for (int j = -1; j <= 1; ++j){
            for (int k = -1; k <= 1; ++k) {
                Cubie& c = getCubie(i, j, k);
                c = Cubie(i, j, k);
                for (int f = 0; f < 6; f++) {
                    if (f == 0 && k == -1) c.faces[f] = whiteTexture;
                    else if (f == 1 && i ==  1) c.faces[f] = redTexture;
                    else if (f == 2 && k ==  1) c.faces[f] = yellowTexture;
                    else if (f == 3 && i == -1) c.faces[f] = orangeTexture;
                    else if (f == 4 && j == -1) c.faces[f] = blueTexture;
                    else if (f == 5 && j ==  1) c.faces[f] = greenTexture;
                    else c.faces[f] = blackTexture;
                }
            }
        }
    }
}

void MainWindow::mousePressEvent(QMouseEvent* event) {
    if (event->button() != Qt::LeftButton) return;

    int px = event->pos().x() - poczX;
    int py = event->pos().y() - poczY;

    if (px < 0 || py < 0 || px >= szer || py >= wys) return;

    // Look up which cubie face is under the cursor
    int pickVal = pickBuf[py * szer + px];
    if (pickVal < 0) return;

    // TODO: Move next to getPickValue so it's next to each other, as it's inverted operation
    // Decode cubie index and face from pick value
    // [k0s0, k0s1, k0s2, k0s3, k0s4, k0s5, k1s0, k1s1, ...]
    int cubieIdx = pickVal / 6;
    clickedFace = pickVal % 6;
    clickedCubieK = cubieIdx % 3 - 1;
    clickedCubieJ = (cubieIdx / 3) % 3 - 1;
    clickedCubieI = cubieIdx / 9 - 1;

    // x
    // [
        // y [
        //    z  [
        //          [f0, f1, f2, f3, f4, f5] 0-5
        //          [f0, f1, f2, f3, f4, f5] 6-11
        //          [f0, f1, f2, f3, f4, f5] 12-17
        //       ]
        //    z [
        //          [f0, f1, f2, f3, f4, f5] 18-23
        //          [f0, f1, f2, f3, f4, f5] 24-29
        //          [f0, f1, f2, f3, f4, f5] 30-35
        //       ]
        //    z []
        //   ]
        // y [ ]
        // y [ ]
    // ]

    isDragging = true;
    dragStartPos = Point(event->pos().x(), event->pos().y());

    dragAxisDetermined = false;
    dragAngle = 0;
}

// determine rotation axis and compute drag angle.
void MainWindow::mouseMoveEvent(QMouseEvent* event) {
    if (!isDragging) return;

    float dx = event->pos().x() - dragStartPos.x;
    float dy = event->pos().y() - dragStartPos.y;

    // Build inverse of the global rotation to map screen drag into cube space
    Matrix4x4 iRX = build_rotation_matrix(0, -rotationX * M_PI / 180.0f);
    Matrix4x4 iRY = build_rotation_matrix(1, -rotationY * M_PI / 180.0f);
    Matrix4x4 iRZ = build_rotation_matrix(2, -rotationZ * M_PI / 180.0f);
    Matrix4x4 invRot = iRZ.multiply(iRY).multiply(iRX);

    // Transform screen drag direction into cube's local space
    Vector4H screenDir(dx, -dy, 0, 0);
    Vector4H cubeDir = invRot.multiplyVector(screenDir);

    // Get the normal of the clicked face
    static const float fnData[6][3] = {
        {0,0,-1}, {1,0,0}, {0,0,1}, {-1,0,0}, {0,-1,0}, {0,1,0}
    };
    Vector4H fn(fnData[clickedFace][0], fnData[clickedFace][1], fnData[clickedFace][2], 0);

    // Cross product gives the rotation axis direction
    Vector4H rotAxis = fn.iloczynWektorowy(cubeDir);

    if (!dragAxisDetermined) {
        // min 5px mouse move
        if (dx*dx + dy*dy < 25) return;

        float ax = fabs(rotAxis.x), ay = fabs(rotAxis.y), az = fabs(rotAxis.z);
        if (ax >= ay && ax >= az) {
            dragAxis = 0;
            dragLayerIdx = clickedCubieI;
        } else if (ay >= ax && ay >= az) {
            dragAxis = 1;
            dragLayerIdx = clickedCubieJ;
        } else {
            dragAxis = 2;
            dragLayerIdx = clickedCubieK;
        }

        dragAxisDetermined = true;
    }

    // Scale the cross product component into a rotation angle
    float comp;
    if (dragAxis == 0)
        comp = rotAxis.x;
    else if (dragAxis == 1)
        comp = rotAxis.y;
    else
        comp = rotAxis.z;

    dragAngle = comp * 90.0f / 100.0f;
    if (dragAngle > 90.0f)
        dragAngle = 90.0f;
    if (dragAngle < -90.0f)
        dragAngle = -90.0f;

    apply_transformations();
}

void MainWindow::mouseReleaseEvent(QMouseEvent* event) {
    if (!isDragging) return;

    if (dragAxisDetermined && fabs(dragAngle) >= 45.0f) {
        bool clockwise = dragAngle < 0;

        // Face cycle order for each rotation axis (CW: a->b->c->d->a)
        static const int cycles[3][4] = {
            {5, 0, 4, 2},  // X: top->front->bottom->back
            {3, 0, 1, 2},  // Y: left->front->right->back
            {5, 1, 4, 3},  // Z: top->right->bottom->left
        };
        const int* c = cycles[dragAxis];

        // Save old state of all 9 cubies in the layer
        std::vector<Cubie> old;
        for (int a = -1; a <= 1; a++)
            for (int b = -1; b <= 1; b++) {
                int ci, cj, ck;
                if (dragAxis == 0)
                    { ci = dragLayerIdx; cj = a; ck = b; }
                else if (dragAxis == 1)
                    { ci = a; cj = dragLayerIdx; ck = b; }
                else
                    { ci = a; cj = b; ck = dragLayerIdx; }
                old.push_back(getCubie(ci, cj, ck));
            }

        for (auto& oc : old) {
            int ni, nj, nk;

            // Compute new grid position after 90-degree rotation
            if (dragAxis == 0) {
                if (clockwise) { ni=oc.gi; nj=oc.gk; nk=-oc.gj; }
                else           { ni=oc.gi; nj=-oc.gk; nk=oc.gj; }
            } else if (dragAxis == 1) {
                if (clockwise) { ni=-oc.gk; nj=oc.gj; nk=oc.gi; }
                else           { ni=oc.gk; nj=oc.gj; nk=-oc.gi; }
            } else {
                if (clockwise) { ni=oc.gj; nj=-oc.gi; nk=oc.gk; }
                else           { ni=-oc.gj; nj=oc.gi; nk=oc.gk; }
            }

            // Place cubie at new position with updated grid indices
            Cubie& dest = getCubie(ni, nj, nk);
            dest = Cubie(ni, nj, nk);
            for (int f = 0; f < 6; f++)
                dest.faces[f] = oc.faces[f];

            // Cycle the 4 faces that rotate around the axis
            if (clockwise) {
                dest.faces[c[1]] = oc.faces[c[0]];
                dest.faces[c[2]] = oc.faces[c[1]];
                dest.faces[c[3]] = oc.faces[c[2]];
                dest.faces[c[0]] = oc.faces[c[3]];
            } else {
                dest.faces[c[0]] = oc.faces[c[1]];
                dest.faces[c[1]] = oc.faces[c[2]];
                dest.faces[c[2]] = oc.faces[c[3]];
                dest.faces[c[3]] = oc.faces[c[0]];
            }
        }
    }

    isDragging = false;
    dragAxisDetermined = false;
    dragAngle = 0;
    apply_transformations();
}

void MainWindow::reset_transformations(){
    rotationX=-15.0f;
    rotationY=20.0f;
    rotationZ=0.0f;
    rotateXSlider->setValue(345);
    rotateYSlider->setValue(20);
    rotateZSlider->setValue(0);

    initCubieTextures();
    apply_transformations();
}

void MainWindow::paintEvent(QPaintEvent*){
    QPainter p(this);
    p.drawImage(poczX, poczY, *img);
}

void MainWindow::apply_transformations() {
    fill_img_with_color(img, 255, 255, 255);
    pickBuf.assign(szer * wys, -1);
    zBuf.assign(szer * wys, 1e30f);

    Matrix4x4 RX = build_rotation_matrix(0, rotationX * M_PI / 180.0f);
    Matrix4x4 RY = build_rotation_matrix(1, rotationY * M_PI / 180.0f);
    Matrix4x4 RZ = build_rotation_matrix(2, rotationZ * M_PI / 180.0f);
    Matrix4x4 globalTransform = RX.multiply(RY).multiply(RZ);

    Matrix4x4 extraRot;
    if (isDragging && dragAxisDetermined)
        extraRot = build_rotation_matrix(dragAxis, dragAngle * M_PI / 180.0f);

    int f = 1000;
    Vector4H camera(0,0,-f,1);

    //2*R + margin
    float offset = 103.0f;

    // Draw all 27 cubies
    for (int i = -1; i <= 1; ++i)
        for (int j = -1; j <= 1; ++j)
            for (int k = -1; k <= 1; ++k) {
                Cubie& cubie = getCubie(i, j, k);
                Matrix4x4 cubiePos = cubie.buildTranslationMatrix(offset);

                bool inDragLayer = isDragging && dragAxisDetermined &&
                                   cubie.isInLayer(dragAxis, dragLayerIdx);

                Matrix4x4 transform;
                if (inDragLayer)
                    transform = globalTransform.multiply(extraRot).multiply(cubiePos);
                else
                    transform = globalTransform.multiply(cubiePos);

                for(int wallIdx = 0; wallIdx < (int)cubeWalls.size(); ++wallIdx)
                    draw_face(transform, cubeWalls[wallIdx], wallIdx, cubie, camera, f);
            }
    update();
}

void MainWindow::draw_face(Matrix4x4 &transform, std::vector<int> &wall, int wallIdx, Cubie &cubie, Vector4H camera, int f) {
    currentTexture = cubie.faces[wallIdx];
    currentPickValue = cubie.getPickValue(wallIdx);

    int tw = currentTexture->width() - 1;
    int th = currentTexture->height() - 1;

    Vector4H v0 = transform.multiplyVector(cubeVertices[wall[0]]);
    Vector4H v1 = transform.multiplyVector(cubeVertices[wall[1]]);
    Vector4H v2 = transform.multiplyVector(cubeVertices[wall[2]]);
    Vector4H v3 = transform.multiplyVector(cubeVertices[wall[3]]);

    Vector4H e1(v1.x-v0.x, v1.y-v0.y, v1.z-v0.z, 1);
    Vector4H e2(v2.x-v0.x, v2.y-v0.y, v2.z-v0.z, 1);
    Vector4H n = e1.iloczynWektorowy(e2);

    Vector4H c(camera.x-v0.x, camera.y-v0.y, camera.z-v0.z, 1);
    if(n.iloczynSkalarny(c) <= 0) return;

    float nLen = sqrt(n.x*n.x + n.y*n.y + n.z*n.z);
    Vector4H nVec(n.x/nLen, n.y/nLen, n.z/nLen, 1);

    // Compute Phong lighting at each vertex
    Vector4H verts[4] = {v0, v1, v2, v3};
    float intensities[4];
    for(int i=0; i<4; ++i)
        intensities[i] = compute_phong_intensity(verts[i], nVec, camera);

    float dist0 = v0.z + f;
    float dist1 = v1.z + f;
    float dist2 = v2.z + f;
    float dist3 = v3.z + f;

    Point p0(v0.x * f / dist0 + szer/2, -v0.y * f / dist0 + wys/2);
    Point p1(v1.x * f / dist1 + szer/2, -v1.y * f / dist1 + wys/2);
    Point p2(v2.x * f / dist2 + szer/2, -v2.y * f / dist2 + wys/2);
    Point p3(v3.x * f / dist3 + szer/2, -v3.y * f / dist3 + wys/2);

    // Triangle 1: vertices 0-1-2
    zA = dist0; zB = dist1; zC = dist2;
    lightA = intensities[0]; lightB = intensities[1]; lightC = intensities[2];
    sourceTriangle = Triangle(Point(0,0), Point(tw,0), Point(tw,th));
    targetTriangle = Triangle(p0, p1, p2);
    fill_triangle();

    // Triangle 2: vertices 0-2-3
    zA = dist0; zB = dist2; zC = dist3;
    lightA = intensities[0]; lightB = intensities[2]; lightC = intensities[3];
    sourceTriangle = Triangle(Point(0,0), Point(tw,th), Point(0,th));
    targetTriangle = Triangle(p0, p2, p3);
    fill_triangle();
}

float MainWindow::compute_phong_intensity(Vector4H P, Vector4H N_hat, Vector4H camera) {
    float ambient = 0.3f, diffuse = 0.7f, specular = 0.5f, m = 20.0f;
    Vector4H lightPos(200, 200, -800, 1);

    // Wektor skierowany do źródła światła L=L_pos - P
    Vector4H L_vec(lightPos.x-P.x, lightPos.y-P.y, lightPos.z-P.z, 1);
    float lLen = sqrt(L_vec.x*L_vec.x + L_vec.y*L_vec.y + L_vec.z*L_vec.z);
    Vector4H L_hat(L_vec.x/lLen, L_vec.y/lLen, L_vec.z/lLen, 1);

    // Wektor skierowany do obserwatora V_pos - p
    Vector4H V_vec(camera.x-P.x, camera.y-P.y, camera.z-P.z, 1);
    float vLen = sqrt(V_vec.x*V_vec.x + V_vec.y*V_vec.y + V_vec.z*V_vec.z);
    Vector4H V_hat(V_vec.x/vLen, V_vec.y/vLen, V_vec.z/vLen, 1);

    // Wektor lustrzanego odbicia ˆR= 2(ˆL•ˆN)ˆN −ˆL
    float LN = L_hat.iloczynSkalarny(N_hat);
    Vector4H R_hat(2*LN*N_hat.x - L_hat.x, 2*LN*N_hat.y - L_hat.y, 2*LN*N_hat.z - L_hat.z, 1);

    float cosBeta = std::max(0.0f, LN);
    float cosAlpha = std::max(0.0f, R_hat.iloczynSkalarny(V_hat));

    return ambient + diffuse * cosBeta + specular * pow(cosAlpha, m);
}

// (0=X, 1=Y, 2=Z).
Matrix4x4 MainWindow::build_rotation_matrix(int axis, float angleRad) {
    Matrix4x4 rot;
    float c = cos(angleRad), s = sin(angleRad);
    if (axis == 0) {
        rot.set_value(1,1, c); rot.set_value(1,2, -s);
        rot.set_value(2,1, s); rot.set_value(2,2, c);
    } else if (axis == 1) {
        rot.set_value(0,0, c); rot.set_value(0,2, s);
        rot.set_value(2,0, -s); rot.set_value(2,2, c);
    } else {
        rot.set_value(0,0, c); rot.set_value(0,1, -s);
        rot.set_value(1,0, s); rot.set_value(1,1, c);
    }
    return rot;
}

void MainWindow::fill_triangle() {
    int ymin = std::min({targetTriangle.a.y, targetTriangle.b.y, targetTriangle.c.y});
    int ymax = std::max({targetTriangle.a.y, targetTriangle.b.y, targetTriangle.c.y});

    for (int y = ymin; y <= ymax; y++) {
        int x1 = -1, x2 = -1;
        if (y >= std::min(targetTriangle.a.y, targetTriangle.b.y) && y < std::max(targetTriangle.a.y, targetTriangle.b.y))
            x1 == -1 ? x1=find_intersection_x(targetTriangle.a, targetTriangle.b, y) : x2=find_intersection_x(targetTriangle.a, targetTriangle.b, y);
        if (y >= std::min(targetTriangle.b.y, targetTriangle.c.y) && y < std::max(targetTriangle.b.y, targetTriangle.c.y))
            x1 == -1 ? x1=find_intersection_x(targetTriangle.b, targetTriangle.c, y) : x2=find_intersection_x(targetTriangle.b, targetTriangle.c, y);
        if (y >= std::min(targetTriangle.c.y, targetTriangle.a.y) && y < std::max(targetTriangle.c.y, targetTriangle.a.y))
            x1 == -1 ? x1=find_intersection_x(targetTriangle.c, targetTriangle.a, y) : x2=find_intersection_x(targetTriangle.c, targetTriangle.a, y);
        if (x1 == -1 || x2 == -1)
            continue;
        draw_scanline(x1, x2, y);
    }
}

int MainWindow::find_intersection_x(Point &p1, Point &p2, int y){
    if (p1.y == p2.y)
        return p1.x;
    return p1.x + (y - p1.y) * (p2.x - p1.x) / (p2.y - p1.y);
}

void MainWindow::draw_scanline(int x1, int x2, int y){
    if (x1 > x2) std::swap(x1, x2);

    for (int x = x1; x <= x2; x++) {
        Point p(x, y);
        // Compute barycentric coordinates (u, v, w)
        float W = float((targetTriangle.b.x - targetTriangle.a.x)*(targetTriangle.c.y - targetTriangle.a.y) - (targetTriangle.c.x - targetTriangle.a.x)*(targetTriangle.b.y - targetTriangle.a.y));

        float v = float((p.x - targetTriangle.a.x)*(targetTriangle.c.y - targetTriangle.a.y) - (targetTriangle.c.x - targetTriangle.a.x)*(p.y - targetTriangle.a.y)) / W;
        float w = float((targetTriangle.b.x - targetTriangle.a.x)*(p.y - targetTriangle.a.y) - (p.x - targetTriangle.a.x)*(targetTriangle.b.y - targetTriangle.a.y)) / W;
        float u = 1.0f - v - w;

        float currentIntensity = u * lightA + v * lightB + w * lightC;

        // Interpolacja- korekcja perspektywy
        float invZ = (u / zA) + (v / zB) + (w / zC);
        float z = 1.0f / invZ;

        if (x < 0 || x >= szer || y < 0 || y >= wys) continue;

        // Pomiń piksel jeśli istnieje już piksel od niego bliższy kamerze
        int bufIdx = y * szer + x;
        if (z >= zBuf[bufIdx])
            continue;
        zBuf[bufIdx] = z;
        pickBuf[bufIdx] = currentPickValue;

        float tex_x = ((u / zA) * sourceTriangle.a.x +
                       (v / zB) * sourceTriangle.b.x +
                       (w / zC) * sourceTriangle.c.x) / invZ;

        float tex_y = ((u / zA) * sourceTriangle.a.y +
                       (v / zB) * sourceTriangle.b.y +
                       (w / zC) * sourceTriangle.c.y) / invZ;

        int R, G, B;
        get_pixel_color(*currentTexture, Point(tex_x, tex_y), R, G, B);
        set_pixel_color(img, p,
                        std::min(255, (int)(R * currentIntensity)),
                        std::min(255, (int)(G * currentIntensity)),
                        std::min(255, (int)(B * currentIntensity)));

    }
}

void MainWindow::get_pixel_color(QImage &image, Point p, int &colorR, int &colorG, int &colorB){
    p.x = std::max(0, std::min(p.x, img->width() - 1));
    p.y = std::max(0, std::min(p.y, img->height() - 1));

    unsigned char *ptr;
    ptr = image.bits();
    colorB=ptr[image.width()*4*p.y+ 4*p.x];
    colorG=ptr[image.width()*4*p.y+ 4*p.x+1];
    colorR=ptr[image.width()*4*p.y+ 4*p.x+2];
}

void MainWindow::fill_img_with_color(QImage *img, int R, int G, int B){
    for(int i=0; i<img->width(); i++) {
        for(int j=0; j<img->height(); j++)
            set_pixel_color(img, Point(i,j), R,G,B);
    }
}

void MainWindow::set_pixel_color(QImage *img, Point p, int colorR, int colorG, int colorB){
    unsigned char *ptr;
    ptr = img->bits();
    if ((p.x>=0)&&(p.y>=0)&&(p.x<img->width())&&(p.y<img->height())) {
        ptr[img->width()*4*p.y + 4*p.x]=colorB;
        ptr[img->width()*4*p.y + 4*p.x+1]=colorG;
        ptr[img->width()*4*p.y + 4*p.x+2]=colorR;
    }
}
