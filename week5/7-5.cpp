#include <iomanip>
#include <iostream>

using namespace std;

class Shape {
public:
    virtual double getArea() const = 0;
    virtual ~Shape() = default;
};

class Rectangle : public Shape {
public:
    Rectangle(double length, double width) : length_(length), width_(width) {}

    double getArea() const override {
        return length_ * width_;
    }

private:
    double length_;
    double width_;
};

class Circle : public Shape {
public:
    explicit Circle(double radius) : radius_(radius) {}

    double getArea() const override {
        constexpr double pi = 3.141592653589793;
        return pi * radius_ * radius_;
    }

private:
    double radius_;
};

class Square : public Rectangle {
public:
    explicit Square(double side) : Rectangle(side, side) {}
};

int main() {
    const Rectangle rectangle(4.0, 3.0);
    const Circle circle(2.0);
    const Square square(5.0);

    cout << fixed << setprecision(2);

    const Shape* shape = &rectangle;
    cout << "Rectangle area = " << shape->getArea() << '\n';

    shape = &circle;
    cout << "Circle area = " << shape->getArea() << '\n';

    shape = &square;
    cout << "Square area = " << shape->getArea() << '\n';

    return 0;
}