#ifndef POINT_H
#define POINT_H
#include <iostream>
class Point{
    private:
        double xP,yP;
        static Point PointRef;
    public:
        Point(double x=0,double y=0);
        double dist(Point& P = PointRef) const;
        bool operator<(const Point&) const;
        double x() const;
        double y() const;
};

#endif