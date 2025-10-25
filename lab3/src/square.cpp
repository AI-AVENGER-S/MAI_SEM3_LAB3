#include "../include/figure.h"
#include "../include/point.h"
#include "../include/square.h"


using namespace std;


Square::Square() : p1{0,0}, p2{0,0} {}
Square::Square(Point a, Point b) : p1(a), p2(b) {}

Square::Square(const Square& other) : p1(other.p1), p2(other.p2) {}
Square& Square::operator=(const Square& other) {
    if (this != &other) {
        p1 = other.p1;
        p2 = other.p2;
    }
    return *this;
}
Square::Square(Square&& other) noexcept : p1(other.p1), p2(other.p2) {}
Square& Square::operator=(Square&& other) noexcept {
    if (this != &other) {
        p1 = other.p1;
        p2 = other.p2;
    }
    return *this;
}

Figure* Square::clone() const {
    return new Square(*this);
}

Point Square::geometricCenter() const  {
    return Point{(p1.x + p2.x) / 2.0, (p1.y + p2.y) / 2.0};
}

double Square::area() const {
    return abs((p1.x - p2.x) * (p1.x - p2.x));
}

void Square::print(ostream& os) const {
    Point p3 = {p1.x, p2.y};
    Point p4 = {p2.x, p1.y};
    os << "Квадрат с точками: " << p1 << " " << p3 << " " << p2 << " " << p4;
}

void Square::read(istream& is) {
    cout << "Введите две ПРОТИВОПОЛОЖНЫЕ точки квадрата: ";
    while (true) {
        is >> p1 >> p2;
        if (abs(p1.x - p2.x) == abs(p1.y - p2.y)) {
            break; 
        } else {
            cout << "Это не квадрат (ширина не равна высоте). Попробуйте снова: ";
        }
    }
}

bool Square::isEqual(const Figure& other) const {
    const Square* otherRect = dynamic_cast<const Square*>(&other);
    if (otherRect == nullptr) {
        return false; 
    }
    return (p1 == otherRect->p1 && p2 == otherRect->p2) ||
            (p1 == otherRect->p2 && p2 == otherRect->p1);
}
