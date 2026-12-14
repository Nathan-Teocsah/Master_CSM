#include <iostream>
#include <vector>
#include <algorithm>
#include "Point.h"
using namespace std;

int main(){
    vector<Point> V = {
        Point(3, 0),
        Point(1, 1),
        Point(0, 1),
        Point(2, 1)
    };

    sort(V.begin(), V.end());

    for (const Point& p : V)
        cout << "(" << p.x() << "," << p.y() << ") ";
    cout << endl;
}