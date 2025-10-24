#include "../include/figure.h"
#include "../include/point.h"


using namespace std;

class Rectangle : public Figure {
private:
    Point p1, p2;

public:
    Rectangle() : p1{0,0}, p2{0,0} {}
    Rectangle(Point a, Point b) : p1(a), p2(b) {}
    
    Rectangle(const Rectangle& other) : p1(other.p1), p2(other.p2) {}
    Rectangle& operator=(const Rectangle& other) {
        if (this != &other) {
            p1 = other.p1;
            p2 = other.p2;
        }
        return *this;
    }
    Rectangle(Rectangle&& other) noexcept : p1(other.p1), p2(other.p2) {}
    Rectangle& operator=(Rectangle&& other) noexcept {
        if (this != &other) {
            p1 = other.p1;
            p2 = other.p2;
        }
        return *this;
    }

    Figure* Rectangle::clone() const override {
        return new Rectangle(*this);
    }

    Point geometricCenter() const override {
        return Point{(p1.x + p2.x) / 2.0, (p1.y + p2.y) / 2.0};
    }

    double area() const override {
        return abs((p1.x - p2.x) * (p1.y - p2.y));
    }

    void print(ostream& os) const override {
        Point p3 = {p1.x, p2.y};
        Point p4 = {p2.x, p1.y};
        os << "Прямоугольник с точками: " << p1 << " " << p3 << " " << p2 << " " << p4;
    }

    void read(istream& is) override {
        cout << "Введите две противоположные точки прямоугольника: ";
        is >> p1 >> p2;
    }

    bool isEqual(const Figure& other) const override {
        const Rectangle* otherRect = dynamic_cast<const Rectangle*>(&other);
        if (otherRect == nullptr) {
            return false; 
        }
        return (p1 == otherRect->p1 && p2 == otherRect->p2) ||
               (p1 == otherRect->p2 && p2 == otherRect->p1);
    }
};