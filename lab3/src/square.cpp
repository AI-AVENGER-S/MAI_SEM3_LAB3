#include "../include/figure.h"
#include "../include/point.h"


using namespace std;

class Square : public Figure {
private:
    Point p1, p2;

public:
    Square() : p1{0,0}, p2{0,0} {}
    Square(Point a, Point b) : p1(a), p2(b) {}
    
    Square(const Square& other) : p1(other.p1), p2(other.p2) {}
    Square& operator=(const Square& other) {
        if (this != &other) {
            p1 = other.p1;
            p2 = other.p2;
        }
        return *this;
    }
    Square(Square&& other) noexcept : p1(other.p1), p2(other.p2) {}
    Square& operator=(Square&& other) noexcept {
        if (this != &other) {
            p1 = other.p1;
            p2 = other.p2;
        }
        return *this;
    }

    Figure* clone() const override {
        return new Square(*this);
    }
    
    Point geometricCenter() const override {
        return Point{(p1.x + p2.x) / 2.0, (p1.y + p2.y) / 2.0};
    }

    double area() const override {
        return abs((p1.x - p2.x) * (p1.x - p2.x));
    }

    void print(ostream& os) const override {
        Point p3 = {p1.x, p2.y};
        Point p4 = {p2.x, p1.y};
        os << "Квадрат с точками: " << p1 << " " << p3 << " " << p2 << " " << p4;
    }

    void read(istream& is) override {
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

    bool isEqual(const Figure& other) const override {
        const Square* otherRect = dynamic_cast<const Square*>(&other);
        if (otherRect == nullptr) {
            return false; 
        }
        return (p1 == otherRect->p1 && p2 == otherRect->p2) ||
               (p1 == otherRect->p2 && p2 == otherRect->p1);
    }
};