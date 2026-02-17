#ifndef POINT_H
#define POINT_H

class Point {
public:
    Point();
    Point(int, int);
    int x;
    int y;

    bool isUnset(){
        return this->x==-1 && this->y==-1;
    }
};

#endif
