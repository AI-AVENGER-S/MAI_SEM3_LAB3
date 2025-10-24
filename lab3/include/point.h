#ifndef POINT_H
#define POINT_H

#include <iostream>

using namespace std;

struct Point {
    double x, y;
    Point(double x = 0, double y = 0) : x(x), y(y) {}

    bool operator==(const Point& other) const;
};

istream& operator>>(istream& istream, Point& point);
ostream& operator<<(ostream& ostream, const Point& point);

#endif