#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "../include/figure.h"
#include "../include/point.h"

using namespace std;


class Rectangle : public Figure {
private:
    Point p1, p2;

public:
    Rectangle();
    Rectangle(Point a, Point b);
    
    Rectangle(const Rectangle& other);
    Rectangle& operator=(const Rectangle& other);
    Rectangle(Rectangle&& other) noexcept;
    Rectangle& operator=(Rectangle&& other) noexcept;
    Figure* clone() const override;

    
    Point geometricCenter() const override;
    double area() const override;
    void print(ostream& os) const override;
    void read(istream& is) override;
    bool isEqual(const Figure& other) const override;
};

#endif