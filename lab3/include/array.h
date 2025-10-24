#ifndef ARRAY_H
#define ARRAY_H

#include "figure.h"
#include <cstddef>
#include <iostream>

class Array {
private:
    Figure** figures_;
    size_t size_;
    size_t capacity_;

    void resize(size_t new_capacity);

public:
    Array(size_t capacity = 10);
    Array(const Array& other);
    Array(Array&& other) noexcept;
    Array& operator=(const Array& other);
    Array& operator=(Array&& other) noexcept;
    ~Array();

    void addFigure(Figure* figure);
    void deleteFigure(size_t index);
    Figure* getFigure(size_t index) const;
    size_t getSize() const;
    size_t getCapacity() const;
    double getTotalArea() const;
    void printFigures() const;
    Figure* operator[](size_t index) const;
};

#endif