#include "../include/figure.h"
#include "../include/point.h"
#include "../include/trapezoid.h"

using namespace std;

double Trapezoid::cross(Point a, Point b) const {
    return a.x * b.y - a.y * b.x;
}

Trapezoid::Trapezoid() : p1{0,0}, p2{0,0}, p3{0,0}, p4{0,0} {}
Trapezoid::Trapezoid(Point a, Point b, Point c, Point d) : p1(a), p2(b), p3(c), p4(d) {}

Trapezoid::Trapezoid(const Trapezoid& other) : p1(other.p1), p2(other.p2), p3(other.p3), p4(other.p4) {}
Trapezoid& Trapezoid::operator=(const Trapezoid& other) {
    if (this != &other) {
        p1 = other.p1;
        p2 = other.p2;
        p3 = other.p3;
        p4 = other.p4;
    }
    return *this;
}
Trapezoid::Trapezoid(Trapezoid&& other) noexcept : p1(other.p1), p2(other.p2), p3(other.p3), p4(other.p4) {}
Trapezoid& Trapezoid::operator=(Trapezoid&& other) noexcept {
    if (this != &other) {
        p1 = other.p1;
        p2 = other.p2;
        p3 = other.p3;
        p4 = other.p4;
    }
    return *this;
}

Figure* Trapezoid::clone() const {
    return new Trapezoid(*this);
}

Point Trapezoid::geometricCenter() const {
    return Point{(p1.x+p2.x+p3.x+p4.x)/4, (p1.y+p2.y+p3.y+p4.y)/4};
}

double Trapezoid::area() const {
    double ans = 0; //обобщенная формула поиска площади любого многоугольника
    ans += cross(p1, p2);
    ans += cross(p2, p3);
    ans += cross(p3, p4);
    ans += cross(p4, p1);

    return abs(ans) / 2.0;
}

void Trapezoid::print(ostream& os) const  {
    os << "Трапеция с точками: " << p1 << " " << p3 << " " << p2 << " " << p4;
}

void Trapezoid::read(istream& is) {
    cout << "Введите четыре точки по часовой стрелке: ";
    is >> p1 >> p2 >> p3 >> p4;
}

bool Trapezoid::isEqual(const Figure& other) const  {
    const Trapezoid* otherRect = dynamic_cast<const Trapezoid*>(&other);
    if (otherRect == nullptr) {
        return false; 
    }
    return (p1 == otherRect->p1 && p2 == otherRect->p2 && 
            p3 == otherRect->p3 && p4 == otherRect->p4);
}