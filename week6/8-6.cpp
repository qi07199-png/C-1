#include <iostream>
using namespace std;

const double PI = 3.141592653589793;

class Shape {
public:
    virtual double getArea() const = 0;
    virtual double getPerim() const = 0;
    virtual ~Shape() {}
};

class Rectangle : public Shape {
private:
    double length, width;

public:
    Rectangle(double l, double w) : length(l), width(w) {}

    double getArea() const override {
        return length * width;
    }

    double getPerim() const override {
        return 2 * (length + width);
    }
};

class Circle : public Shape {
private:
    double radius;

public:
    Circle(double r) : radius(r) {}

    double getArea() const override {
        return PI * radius * radius;
    }

    double getPerim() const override {
        return 2 * PI * radius;
    }
};

// 通过基类引用调用不同图形的面积和周长函数
void show(const Shape& shape) {
    cout << "Area = " << shape.getArea() << endl;
    cout << "Perimeter = " << shape.getPerim() << endl;
}

int main() {
    Rectangle rect(5, 3);
    Circle circle(3);

    cout << "Rectangle (5 x 3)" << endl;
    show(rect);
    cout << "Circle (r = 3)" << endl;
    show(circle);
    return 0;
}
