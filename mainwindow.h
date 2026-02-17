#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QGroupBox>
#include <QPainter>
#include <QImage>
#include <QMouseEvent>
#include <point.h>
#include <QSlider>
#include <QLabel>
#include <QSlider>
#include <QLabel>
#include <QButtonGroup>
#include <QComboBox>
#include <QCheckBox>
#include <QVBoxLayout>
#include <vector4h.h>
#include <matrix4x4.h>
#include <triangle.h>
#include <cubie.h>
#include <vector>

class MainWindow : public QWidget{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = 0);
    ~MainWindow();
private:
    QImage *img;
    QImage *currentTexture;

    QImage *orangeTexture;
    QImage *yellowTexture;
    QImage *redTexture;
    QImage *greenTexture;
    QImage *blueTexture;
    QImage *whiteTexture;
    QImage *blackTexture;

    float lightA, lightB, lightC;

    Cubie cubies[3][3][3];

    // Pick buffer for mouse hit detection
    std::vector<int> pickBuf;
    int currentPickValue;

    // Z-buffer for depth testing
    std::vector<float> zBuf;

    // Drag state
    bool isDragging;
    bool dragAxisDetermined;
    Point dragStartPos;
    int clickedCubieI, clickedCubieJ, clickedCubieK; // -1, 0, or 1
    int clickedFace;   // 0-5
    int dragAxis;      // 0=X, 1=Y, 2=Z
    int dragLayerIdx;  // -1, 0, or 1
    float dragAngle;   // current visual rotation angle in degrees

    QPushButton *exitButton;
    QPushButton *resetButton;
    QGroupBox *group;
    QButtonGroup* layersGroup;
    QVBoxLayout *boxLayout;

    QLabel *rotateXLabel;
    QSlider *rotateXSlider;
    QLabel *rotateYLabel;
    QSlider *rotateYSlider;
    QLabel *rotateZLabel;
    QSlider *rotateZSlider;

    std::vector<Vector4H> cubeVertices;
    std::vector<std::vector<int>> cubeWalls;

    Triangle sourceTriangle;
    Triangle targetTriangle;

    int szer;
    int wys;
    int poczX;
    int poczY;
    float rotationX;
    float rotationY;
    float rotationZ;

    float zA, zB, zC;

    void set_pixel_color(QImage *img, Point p, int colorR, int colorG, int colorB);
    void fill_img_with_color(QImage *img,int R, int G, int B);
    void apply_transformations();
    void get_pixel_color(QImage &image, Point p, int &colorR, int &colorG, int &colorB);
    void draw_scanline(int x1, int x2, int y);
    int find_intersection_x(Point &p1, Point &p2, int y);
    void fill_triangle();
    void initCubieTextures();
    Cubie& getCubie(int i, int j, int k);
    Matrix4x4 build_rotation_matrix(int axis, float angleRad);
    float compute_phong_intensity(Vector4H vertex, Vector4H normal, Vector4H camera);
    void draw_face(Matrix4x4 &transform, std::vector<int> &wall, int wallIdx, Cubie &cubie, Vector4H camera, int f);
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private slots:
    void paintEvent(QPaintEvent*);
    void reset_transformations();
};
