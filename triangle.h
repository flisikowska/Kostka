#ifndef TRIANGLE_H
#define TRIANGLE_H

#include <point.h>


class Triangle
{
public:
    Triangle();
    Triangle(Point, Point, Point);
    Point a;
    Point b;
    Point c;
    void resetValues();
};

#endif
