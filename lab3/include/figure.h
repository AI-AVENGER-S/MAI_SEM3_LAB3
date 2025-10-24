#ifndef FIGURE_H
#define FIGURE_H

#include <iostream>
#include "point.h"  

using namespace std;

class Figure {
public:
    virtual ~Figure() = default;

    virtual Figure* clone() const = 0;
    virtual Point geometricCenter() const = 0;
    virtual double area() const = 0;
    virtual void print(ostream& os) const = 0;
    virtual void read(istream& is) = 0;

    operator double() const {
        return area();
    }
    
    Figure() = default;
    Figure(const Figure& other) = default;
    Figure& operator=(const Figure& other) = default;
    Figure(Figure&& other) noexcept = default;
    Figure& operator=(Figure&& other) noexcept = default;
    

    virtual bool isEqual(const Figure& other) const = 0;
};

ostream& operator<<(ostream& os, const Figure& fig);
istream& operator>>(istream& is, Figure& fig);
bool operator==(const Figure& a, const Figure& b);
bool operator!=(const Figure& a, const Figure& b);

#endif 
