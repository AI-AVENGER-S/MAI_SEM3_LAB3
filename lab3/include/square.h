#ifndef SQUARE_H
#define SQUARE_H

#include "../include/figure.h"
#include "../include/point.h"

using namespace std;


class Square : public Figure {
private:
    Point p1, p2;

public:
    Square();
    Square(Point a, Point b);
    
    Square(const Square& other);
    Square& operator=(const Square& other);
    Square(Square&& other) noexcept;
    Square& operator=(Square&& other) noexcept;
    Figure* clone() const override;

    
    Point geometricCenter() const override;
    double area() const override;
    void print(ostream& os) const override;
    void read(istream& is) override;
    bool isEqual(const Figure& other) const override;
};

#endif