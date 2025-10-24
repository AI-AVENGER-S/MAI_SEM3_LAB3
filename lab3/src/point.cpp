#include "../include/point.h"

using namespace std;

istream& operator>>(istream& is, Point& p) {
    is >> p.x >> p.y;
    return is;
}

ostream& operator<<(ostream& os, const Point& p) {
    os << "(" << p.x << ", " << p.y << ")";
    return os;
}

bool Point::operator==(const Point& other) const {
    return abs(x - other.x) < 1e-9 && abs(y - other.y) < 1e-9;
}
