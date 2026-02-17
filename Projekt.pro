QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    cubie.cpp \
    main.cpp \
    mainwindow.cpp \
    matrix4x4.cpp \
    point.cpp \
    triangle.cpp \
    vector4h.cpp

HEADERS += \
    cubie.h \
    mainwindow.h \
    matrix4x4.h \
    point.h \
    triangle.h \
    vector4h.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    images/OnoVDe.gif \
    images/blue.png \
    images/green.jpg \
    images/orange.png \
    images/red.jpeg \
    images/white.jpg \
    images/yellow.jpg \
    images/yellow2.jpg
