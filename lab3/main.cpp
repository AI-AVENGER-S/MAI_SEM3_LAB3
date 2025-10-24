#include "include/array.h"
#include "include/point.h"
#include "include/figure.h"
#include "include/trapezoid.h"
#include "include/rectangle.h"
#include "include/square.h"
#include <iostream>

using namespace std;

int main() {
    Trapezoid trapezoid({0, 0}, {4, 0}, {3, 3}, {1, 3});
    Rectangle rectangle({0, 0}, {5, 3});
    Square square({0, 0}, {4, 4});

    cout << "Трапеция: ";
    trapezoid.print(cout);
    cout << " Центр: " << trapezoid.geometricCenter() << " ";
    cout << "Площадь: " << trapezoid.area() << endl;

    cout << "Прямоугольник: ";
    rectangle.print(cout);
    cout << " Центр: " << rectangle.geometricCenter() << " ";
    cout << "Площадь: " << rectangle.area() << endl;

    cout << "Квадрат: ";
    square.print(cout);
    cout << " Центр: " << square.geometricCenter() << " ";
    cout << "Площадь: " << square.area() << endl << endl;

    Array arr;
    arr.addFigure(new Trapezoid(trapezoid));
    arr.addFigure(new Rectangle(rectangle));
    arr.addFigure(new Square(square));

    cout << "Все фигуры в массиве:" << endl;
    arr.printFigures();

    cout << "Общая площадь всех фигур: " << arr.getTotalArea() << endl;

    Figure* figure = arr[1];
    cout << "Фигура по индексу 1: ";
    figure->print(cout);
    cout << " Площадь: " << figure->area() << endl << endl;

    Trapezoid trapezoid2({0, 0}, {4, 0}, {3, 3}, {1, 3});
    Trapezoid trapezoid3({0, 0}, {5, 0}, {4, 3}, {1, 3});
    
    cout << "Трапеция1 == Трапеция2 (одинаковые): " << (trapezoid.isEqual(trapezoid2) ? "true" : "false") << endl;
    cout << "Трапеция1 == Трапеция3 (разные): " << (trapezoid.isEqual(trapezoid3) ? "true" : "false") << endl << endl;

    Rectangle rectangle2({0, 0}, {5, 3}); 
    Rectangle rectangle3({0, 0}, {4, 3}); 
    
    cout << "Прямоугольник1 == Прямоугольник2 (одинаковые): " << (rectangle.isEqual(rectangle2) ? "true" : "false") << endl;
    cout << "Прямоугольник1 == Прямоугольник3 (разные): " << (rectangle.isEqual(rectangle3) ? "true" : "false") << endl << endl;

    Figure* figures[] = {
        new Trapezoid({0, 0}, {3, 0}, {2, 2}, {1, 2}),
        new Rectangle({0, 0}, {2, 1}),
        new Square({0, 0}, {2, 2})
    };

    cout << "Динамически созданные фигуры:" << endl;
    for (int i = 0; i < 3; ++i) {
        cout << "Фигура " << i << " тип: ";
        if (dynamic_cast<Trapezoid*>(figures[i])) 
            cout << "Трапеция, ";
        else if (dynamic_cast<Rectangle*>(figures[i])) 
            cout << "Прямоугольник, ";
        else if (dynamic_cast<Square*>(figures[i])) 
            cout << "Квадрат, ";
        
        cout << "Площадь: " << figures[i]->area() << endl;
        delete figures[i];
    }



    cout << endl << "Тестирование удаления фигур:" << endl;
    cout << "Размер массива до удаления: " << arr.getSize() << endl;
    arr.deleteFigure(0);
    cout << "Размер массива после удаления: " << arr.getSize() << endl;
    
    cout << "Оставшиеся фигуры:" << endl;
    arr.printFigures();
    cout << "Общая площадь после удаления: " << arr.getTotalArea() << endl;

    return 0;
}