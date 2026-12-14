#include <iostream>
#include <cmath>
#include "Point.h"
using namespace std;

Point::Point(double x, double y):xP(x),yP(y){};
Point Point::PointRef(0,0);

double Point::dist(Point& Q) const{
    double x = xP - Q.xP;
    double y = yP - Q.yP;
    return sqrt(x*x+y*y);
};

bool Point::operator<(const Point& P) const
{
    return dist() < P.dist();
}

double Point::x()const{return xP;}

double Point::y()const{return yP;}