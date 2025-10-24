#include <gtest/gtest.h>
#include "point.h"
#include "trapezoid.h"
#include "rectangle.h"
#include "square.h"
#include "array.h"

TEST(PointTest, DefaultConstructor) {
    Point p;
    EXPECT_DOUBLE_EQ(p.x, 0.0);
    EXPECT_DOUBLE_EQ(p.y, 0.0);
}

TEST(PointTest, ParameterizedConstructor) {
    Point p(3.5, 2.1);
    EXPECT_DOUBLE_EQ(p.x, 3.5);
    EXPECT_DOUBLE_EQ(p.y, 2.1);
}

TEST(PointTest, EqualityOperator) {
    Point p1(1.0, 2.0);
    Point p2(1.0, 2.0);
    Point p3(1.0, 2.000000001); 
    Point p4(1.5, 2.0); 
    
    EXPECT_TRUE(p1 == p2);
    EXPECT_TRUE(p1 == p3); 
}

TEST(PointTest, InputOutput) {
    Point p(1.5, 2.5);
    std::stringstream ss;
    ss << p;
    EXPECT_EQ(ss.str(), "(1.5, 2.5)");
}

TEST(TrapezoidTest, DefaultConstructor) {
    Trapezoid t;
    Point center = t.geometricCenter();
    EXPECT_DOUBLE_EQ(center.x, 0.0);
    EXPECT_DOUBLE_EQ(center.y, 0.0);
    EXPECT_DOUBLE_EQ(t.area(), 0.0);
}

TEST(TrapezoidTest, AreaCalculation) {
    Trapezoid t({0, 0}, {4, 0}, {3, 3}, {1, 3});
    EXPECT_NEAR(t.area(), 7.5, 1e-9);
}

TEST(TrapezoidTest, GeometricCenter) {
    Trapezoid t({0, 0}, {4, 0}, {3, 3}, {1, 3});
    Point center = t.geometricCenter();
    EXPECT_NEAR(center.x, 2.0, 1e-9);
    EXPECT_NEAR(center.y, 1.5, 1e-9);
}

TEST(RectangleTest, DefaultConstructor) {
    Rectangle r;
    EXPECT_DOUBLE_EQ(r.area(), 0.0);
}

TEST(RectangleTest, AreaCalculation) {
    Rectangle r({0, 0}, {5, 3});
    EXPECT_DOUBLE_EQ(r.area(), 15.0);
}

TEST(RectangleTest, GeometricCenter) {
    Rectangle r({0, 0}, {4, 2});
    Point center = r.geometricCenter();
    EXPECT_DOUBLE_EQ(center.x, 2.0);
    EXPECT_DOUBLE_EQ(center.y, 1.0);
}

// Тесты для Square
TEST(SquareTest, DefaultConstructor) {
    Square s;
    EXPECT_DOUBLE_EQ(s.area(), 0.0);
}

TEST(SquareTest, AreaCalculation) {
    Square s({0, 0}, {4, 4});
    EXPECT_DOUBLE_EQ(s.area(), 16.0);
}

TEST(SquareTest, GeometricCenter) {
    Square s({0, 0}, {4, 4});
    Point center = s.geometricCenter();
    EXPECT_DOUBLE_EQ(center.x, 2.0);
    EXPECT_DOUBLE_EQ(center.y, 2.0);
}

// Тесты для Array
TEST(ArrayTest, DefaultConstructor) {
    Array arr;
    EXPECT_EQ(arr.getSize(), 0);
    EXPECT_GE(arr.getCapacity(), 1);
}

TEST(ArrayTest, AddFigures) {
    Array arr;
    arr.addFigure(new Trapezoid({0, 0}, {4, 0}, {3, 3}, {1, 3}));
    arr.addFigure(new Rectangle({0, 0}, {5, 3}));
    arr.addFigure(new Square({0, 0}, {4, 4}));
    
    EXPECT_EQ(arr.getSize(), 3);
}

TEST(ArrayTest, TotalArea) {
    Array arr;
    arr.addFigure(new Rectangle({0, 0}, {2, 2}));   // Площадь: 4
    arr.addFigure(new Square({0, 0}, {3, 3}));      // Площадь: 9
    arr.addFigure(new Trapezoid({0,0}, {4,0}, {3,2}, {1,2})); // Площадь: ~6
    
    double total = arr.getTotalArea();
    EXPECT_NEAR(total, 19.0, 1e-9);
}

TEST(ArrayTest, DeleteFigure) {
    Array arr;
    arr.addFigure(new Rectangle({0, 0}, {2, 2}));
    arr.addFigure(new Square({0, 0}, {3, 3}));
    
    EXPECT_EQ(arr.getSize(), 2);
    arr.deleteFigure(0);
    EXPECT_EQ(arr.getSize(), 1);
    
    // Проверим, что остался квадрат
    Figure* fig = arr[0];
    Square* square = dynamic_cast<Square*>(fig);
    EXPECT_NE(square, nullptr);
}

TEST(ArrayTest, CopyConstructor) {
    Array arr1;
    arr1.addFigure(new Rectangle({0, 0}, {2, 2}));
    arr1.addFigure(new Square({0, 0}, {3, 3}));
    
    Array arr2(arr1); // Копирование
    
    EXPECT_EQ(arr1.getSize(), arr2.getSize());
    EXPECT_NE(arr1[0], arr2[0]); // Должны быть разные указатели (глубокое копирование)
    
    // Проверим, что фигуры одинаковые
    EXPECT_TRUE(arr1[0]->isEqual(*arr2[0]));
}

TEST(ArrayTest, MoveConstructor) {
    Array arr1;
    arr1.addFigure(new Rectangle({0, 0}, {2, 2}));
    size_t originalSize = arr1.getSize();
    
    Array arr2(std::move(arr1)); // Перемещение
    
    EXPECT_EQ(arr2.getSize(), originalSize);
    EXPECT_EQ(arr1.getSize(), 0); // Исходный массив должен быть пуст
}

TEST(ArrayTest, AssignmentOperator) {
    Array arr1;
    arr1.addFigure(new Rectangle({0, 0}, {2, 2}));
    
    Array arr2;
    arr2 = arr1; // Присваивание
    
    EXPECT_EQ(arr1.getSize(), arr2.getSize());
    EXPECT_NE(arr1[0], arr2[0]); // Глубокое копирование
    EXPECT_TRUE(arr1[0]->isEqual(*arr2[0]));
}

// Интеграционные тесты
TEST(IntegrationTest, FigurePolymorphism) {
    Figure* figures[3];
    figures[0] = new Trapezoid({0, 0}, {4, 0}, {3, 3}, {1, 3});
    figures[1] = new Rectangle({0, 0}, {5, 3});
    figures[2] = new Square({0, 0}, {4, 4});
    
    double totalArea = 0;
    for (int i = 0; i < 3; ++i) {
        totalArea += figures[i]->area();
        Point center = figures[i]->geometricCenter();
        EXPECT_GE(center.x, 0.0); // Центр должен быть в разумных пределах
        EXPECT_GE(center.y, 0.0);
    }
    
    EXPECT_GT(totalArea, 0.0);
    
    // Очистка
    for (int i = 0; i < 3; ++i) {
        delete figures[i];
    }
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}