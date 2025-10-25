#include "../include/figure.h"
#include "../include/point.h"
#include "../include/rectangle.h"


Rectangle::Rectangle() : p1{0,0}, p2{0,0} {}

Rectangle::Rectangle(Point a, Point b) : p1(a), p2(b) {}

Rectangle::Rectangle(const Rectangle& other) : p1(other.p1), p2(other.p2) {}

Rectangle& Rectangle::operator=(const Rectangle& other) {
    if (this != &other) {
        p1 = other.p1;
        p2 = other.p2;
    }
    return *this;
}

Rectangle::Rectangle(Rectangle&& other) noexcept : p1(other.p1), p2(other.p2) {}

Rectangle& Rectangle::operator=(Rectangle&& other) noexcept {
    if (this != &other) {
        p1 = other.p1;
        p2 = other.p2;
    }
    return *this;
}

Figure* Rectangle::clone() const {
    return new Rectangle(*this);
}

Point Rectangle::geometricCenter() const {
    return Point{(p1.x + p2.x) / 2.0, (p1.y + p2.y) / 2.0};
}

double Rectangle::area() const {
    return abs((p1.x - p2.x) * (p1.y - p2.y));
}

void Rectangle::print(ostream& os) const {
    Point p3 = {p1.x, p2.y};
    Point p4 = {p2.x, p1.y};
    os << "Прямоугольник с точками: " << p1 << " " << p3 << " " << p2 << " " << p4;
}

void Rectangle::read(istream& is) {
    cout << "Введите две противоположные точки прямоугольника: ";
    is >> p1 >> p2;
}

bool Rectangle::isEqual(const Figure& other) const {
    const Rectangle* otherRect = dynamic_cast<const Rectangle*>(&other);
    if (otherRect == nullptr) {
        return false; 
    }
    return (p1 == otherRect->p1 && p2 == otherRect->p2) ||
           (p1 == otherRect->p2 && p2 == otherRect->p1);
}