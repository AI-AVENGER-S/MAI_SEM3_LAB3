#include "../include/array.h"
#include <algorithm>
#include <utility>

using namespace std;


void Array::resize(size_t new_capacity) {
    Figure** new_figures = new Figure*[new_capacity];
    
    for (size_t i = 0; i < size_; ++i) {
        new_figures[i] = figures_[i];
    }
    
    for (size_t i = size_; i < new_capacity; ++i) {
        new_figures[i] = nullptr;
    }
    
    delete[] figures_;
    figures_ = new_figures;
    capacity_ = new_capacity;
}

Array::Array(size_t capacity) : size_(0), capacity_(capacity > 0 ? capacity : 1) {
    figures_ = new Figure*[capacity_];
    for (size_t i = 0; i < capacity_; ++i) {
        figures_[i] = nullptr;
    }
}

Array::Array(Array&& other) noexcept: figures_(other.figures_), size_(other.size_), capacity_(other.capacity_) {
    other.figures_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

Array::Array(const Array& other) : size_(other.size_), capacity_(other.capacity_) {
    figures_ = new Figure*[capacity_];
    for (size_t i = 0; i < capacity_; ++i) {
        figures_[i] = nullptr;
    }
    
    for (size_t i = 0; i < size_; ++i) {
        if (other.figures_[i] != nullptr) {
            figures_[i] = other.figures_[i]->clone();
        }
    }
}

Array& Array::operator=(const Array& other) {
    if (this != &other) {
        Array temp(other);
        swap(figures_, temp.figures_);
        swap(size_, temp.size_);
        swap(capacity_, temp.capacity_);
    }
    return *this;
}

Array& Array::operator=(Array&& other) noexcept {
    if (this != &other) {
        for (size_t i = 0; i < size_; ++i) {
            delete figures_[i];
        }
        delete[] figures_;
        
        figures_ = other.figures_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        
        other.figures_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

Array::~Array() {
    for (size_t i = 0; i < size_; ++i) {
        delete figures_[i];
    }
    delete[] figures_;
}

void Array::addFigure(Figure* figure) {
    if (figure == nullptr) return;
    
    if (size_ >= capacity_) {
        resize(capacity_ * 2);
    }
    figures_[size_++] = figure;
}

void Array::deleteFigure(size_t index) {
    if (index >= size_) return;
    
    delete figures_[index];
    
    for (size_t i = index; i < size_ - 1; ++i) {
        figures_[i] = figures_[i + 1];
    }
    
    figures_[--size_] = nullptr;
}

Figure* Array::getFigure(size_t index) const {
    if (index >= size_) return nullptr;
    return figures_[index];
}

size_t Array::getSize() const {
    return size_;
}

size_t Array::getCapacity() const {
    return capacity_;
}

double Array::getTotalArea() const {
    double total = 0.0;
    for (size_t i = 0; i < size_; ++i) {
        if (figures_[i] != nullptr) {
            total += static_cast<double>(*figures_[i]);
        }
    }
    return total;
}

void Array::printFigures() const {
    for (size_t i = 0; i < size_; ++i) {
        if (figures_[i] != nullptr) {
            cout << "Фигура " << i + 1 << ": ";
            figures_[i]->print(cout);
            Point center = figures_[i]->geometricCenter();
            cout << " Центр: " << center << " Площадь: " << static_cast<double>(*figures_[i]) << endl;
        }
    }
}

Figure* Array::operator[](size_t index) const {
    return getFigure(index);
}