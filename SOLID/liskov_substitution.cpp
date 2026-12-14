#include <iostream>

class Shape {
public:
    virtual ~Shape() = default;

    [[nodiscard]]
    virtual double area() const = 0;
};

class Rectangle final : public Shape {
private:
    double width_;
    double height_;
public:
    Rectangle(double width, double height)
        : width_(width), height_(height) {}

    [[nodiscard]]
    double area() const override {
        return width_ * height_;
    }
};


class Circle final : public Shape {
private:
    double radius_;
public:
    explicit Circle(double radius)
        : radius_(radius) {}

    [[nodiscard]]
    double area() const override {
        return 3.14 * radius_ * radius_;
    }
};

void print_area(const Shape& shape) {
    std::cout << "Area: " << shape.area() << '\n';
}

int main() {
    const Rectangle rectangle(4.0, 5.0);
    const Circle circle(3.0);

    print_area(rectangle);
    print_area(circle);
}
