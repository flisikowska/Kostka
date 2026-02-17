#include "triangle.h"

Triangle::Triangle(){}

Triangle::Triangle(Point a, Point b, Point c): a(a), b(b), c(c) {}

void Triangle::resetValues(){
    a=Point(-1,-1);
    b=Point(-1,-1);
    c=Point(-1,-1);
}
