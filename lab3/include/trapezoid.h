#ifndef TRAPEZOID_H
#define TRAPEZOID_H

#include "../include/figure.h"
#include "../include/point.h"

using namespace std;


class Trapezoid : public Figure {
private:
    Point p1, p2, p3, p4;
    double cross(Point a, Point b) const;

public:
    Trapezoid();
    Trapezoid(Point a, Point b, Point c, Point d);
    
    Trapezoid(const Trapezoid& other);
    Trapezoid& operator=(const Trapezoid& other);
    Trapezoid(Trapezoid&& other) noexcept;
    Trapezoid& operator=(Trapezoid&& other) noexcept;
    Figure* clone() const override;

    
    Point geometricCenter() const override;
    double area() const override;
    void print(ostream& os) const override;
    void read(istream& is) override;
    bool isEqual(const Figure& other) const override;
};

#endif