#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <cmath>
#include <iomanip>

// Abstract base class Shape
class Shape {
public:
    virtual ~Shape() = default;
    virtual double getArea() const = 0;
    virtual double getPerimeter() const = 0;
    virtual void printInfo() const = 0;
};

// Colorable interface
class Colorable {
public:
    virtual ~Colorable() = default;
    virtual void setColor(std::string color) = 0;
    virtual const char* getColor() const = 0;
};

// Circle class
class Circle : public Shape {
private:
    double radius;

public:
    Circle(double r) : radius(r) {}
    Circle(const Circle& other) : radius(other.radius) {}
    Circle(Circle&& other) noexcept : radius(other.radius) { other.radius = 0; }
    
    double getRadius() const { return radius; }
    void setRadius(double r) { radius = r; }
    
    double getArea() const override {
        return M_PI * radius * radius;
    }
    
    double getPerimeter() const override {
        return 2 * M_PI * radius;
    }
    
    void printInfo() const override {
        std::cout << "Circle: radius = " << radius 
                  << ", area = " << std::fixed << std::setprecision(2) << getArea()
                  << ", perimeter = " << getPerimeter() << std::endl;
    }
};

// Rectangle class
class Rectangle : public Shape {
protected:
    double width, height;

public:
    Rectangle(double w, double h) : width(w), height(h) {}
    Rectangle(const Rectangle& other) : width(other.width), height(other.height) {}
    Rectangle(Rectangle&& other) noexcept : width(other.width), height(other.height) {
        other.width = other.height = 0;
    }
    
    double getWidth() const { return width; }
    double getHeight() const { return height; }
    void setWidth(double w) { width = w; }
    void setHeight(double h) { height = h; }
    
    double getArea() const override {
        return width * height;
    }
    
    double getPerimeter() const override {
        return 2 * (width + height);
    }
    
    void printInfo() const override {
        std::cout << "Rectangle: width = " << width << ", height = " << height
                  << ", area = " << std::fixed << std::setprecision(2) << getArea()
                  << ", perimeter = " << getPerimeter() << std::endl;
    }
};

// Square class (inherits from Rectangle)
class Square : public Rectangle {
public:
    Square(double side) : Rectangle(side, side) {}
    Square(const Square& other) : Rectangle(other) {}
    Square(Square&& other) noexcept : Rectangle(std::move(other)) {}
    
    double getSide() const { return width; }
    void setSide(double side) { width = height = side; }
    
    void printInfo() const override {
        std::cout << "Square: side = " << width
                  << ", area = " << std::fixed << std::setprecision(2) << getArea()
                  << ", perimeter = " << getPerimeter() << std::endl;
    }
};

// Triangle class
class Triangle : public Shape {
private:
    double a, b, c;

public:
    Triangle(double side_a, double side_b, double side_c) : a(side_a), b(side_b), c(side_c) {}
    Triangle(const Triangle& other) : a(other.a), b(other.b), c(other.c) {}
    Triangle(Triangle&& other) noexcept : a(other.a), b(other.b), c(other.c) {
        other.a = other.b = other.c = 0;
    }
    
    double getSideA() const { return a; }
    double getSideB() const { return b; }
    double getSideC() const { return c; }
    void setSides(double side_a, double side_b, double side_c) { a = side_a; b = side_b; c = side_c; }
    
    double getArea() const override {
        double s = (a + b + c) / 2;
        return sqrt(s * (s - a) * (s - b) * (s - c)); // Geron's formula
    }
    
    double getPerimeter() const override {
        return a + b + c;
    }
    
    void printInfo() const override {
        std::cout << "Triangle: sides = " << a << ", " << b << ", " << c
                  << ", area = " << std::fixed << std::setprecision(2) << getArea()
                  << ", perimeter = " << getPerimeter() << std::endl;
    }
};

// Ellipse class
class Ellipse : public Shape {
private:
    double a, b; // semi-major and semi-minor axes

public:
    Ellipse(double semi_major, double semi_minor) : a(semi_major), b(semi_minor) {}
    Ellipse(const Ellipse& other) : a(other.a), b(other.b) {}
    Ellipse(Ellipse&& other) noexcept : a(other.a), b(other.b) { other.a = other.b = 0; }
    
    double getSemiMajor() const { return a; }
    double getSemiMinor() const { return b; }
    void setAxes(double semi_major, double semi_minor) { a = semi_major; b = semi_minor; }
    
    double getArea() const override {
        return M_PI * a * b;
    }
    
    double getPerimeter() const override {
        // Approximation for ellipse perimeter
        return M_PI * (3 * (a + b) - sqrt((3 * a + b) * (a + 3 * b)));
    }
    
    void printInfo() const override {
        std::cout << "Ellipse: semi-major = " << a << ", semi-minor = " << b
                  << ", area = " << std::fixed << std::setprecision(2) << getArea()
                  << ", perimeter = " << getPerimeter() << std::endl;
    }
};

// Pentagon class (regular pentagon)
class Pentagon : public Shape {
private:
    double side;

public:
    Pentagon(double s) : side(s) {}
    Pentagon(const Pentagon& other) : side(other.side) {}
    Pentagon(Pentagon&& other) noexcept : side(other.side) { other.side = 0; }
    
    double getSide() const { return side; }
    void setSide(double s) { side = s; }
    
    double getArea() const override {
        return (sqrt(25 + 10 * sqrt(5)) / 4) * side * side;
    }
    
    double getPerimeter() const override {
        return 5 * side;
    }
    
    void printInfo() const override {
        std::cout << "Pentagon: side = " << side
                  << ", area = " << std::fixed << std::setprecision(2) << getArea()
                  << ", perimeter = " << getPerimeter() << std::endl;
    }
};

// Hexagon class (regular hexagon)
class Hexagon : public Shape {
private:
    double side;

public:
    Hexagon(double s) : side(s) {}
    Hexagon(const Hexagon& other) : side(other.side) {}
    Hexagon(Hexagon&& other) noexcept : side(other.side) { other.side = 0; }
    
    double getSide() const { return side; }
    void setSide(double s) { side = s; }
    
    double getArea() const override {
        return (3 * sqrt(3) / 2) * side * side;
    }
    
    double getPerimeter() const override {
        return 6 * side;
    }
    
    void printInfo() const override {
        std::cout << "Hexagon: side = " << side
                  << ", area = " << std::fixed << std::setprecision(2) << getArea()
                  << ", perimeter = " << getPerimeter() << std::endl;
    }
};

// Trapezoid class
class Trapezoid : public Shape {
private:
    double a, b; // parallel sides
    double h;    // height

public:
    Trapezoid(double base1, double base2, double height) : a(base1), b(base2), h(height) {}
    Trapezoid(const Trapezoid& other) : a(other.a), b(other.b), h(other.h) {}
    Trapezoid(Trapezoid&& other) noexcept : a(other.a), b(other.b), h(other.h) {
        other.a = other.b = other.h = 0;
    }
    
    double getBase1() const { return a; }
    double getBase2() const { return b; }
    double getHeight() const { return h; }
    void setDimensions(double base1, double base2, double height) { a = base1; b = base2; h = height; }
    
    double getArea() const override {
        return ((a + b) / 2) * h;
    }
    
    double getPerimeter() const override {
        // Simplified calculation assuming isosceles trapezoid
        double leg = sqrt(h * h + pow((a - b) / 2, 2));
        return a + b + 2 * leg;
    }
    
    void printInfo() const override {
        std::cout << "Trapezoid: base1 = " << a << ", base2 = " << b << ", height = " << h
                  << ", area = " << std::fixed << std::setprecision(2) << getArea()
                  << ", perimeter = " << getPerimeter() << std::endl;
    }
};

// Parallelogram class
class Parallelogram : public Shape {
private:
    double base, side, height;

public:
    Parallelogram(double b, double s, double h) : base(b), side(s), height(h) {}
    Parallelogram(const Parallelogram& other) : base(other.base), side(other.side), height(other.height) {}
    Parallelogram(Parallelogram&& other) noexcept : base(other.base), side(other.side), height(other.height) {
        other.base = other.side = other.height = 0;
    }
    
    double getBase() const { return base; }
    double getSide() const { return side; }
    double getHeight() const { return height; }
    void setDimensions(double b, double s, double h) { base = b; side = s; height = h; }
    
    double getArea() const override {
        return base * height;
    }
    
    double getPerimeter() const override {
        return 2 * (base + side);
    }
    
    void printInfo() const override {
        std::cout << "Parallelogram: base = " << base << ", side = " << side << ", height = " << height
                  << ", area = " << std::fixed << std::setprecision(2) << getArea()
                  << ", perimeter = " << getPerimeter() << std::endl;
    }
};

// ColoredShape class with multiple inheritance
class ColoredShape : public Shape, public Colorable {
private:
    std::unique_ptr<Shape> shape;
    std::string color;

public:
    ColoredShape(std::unique_ptr<Shape> s, std::string c) : shape(std::move(s)), color(c) {}
    
    void setColor(std::string c) override {
        color = c;
    }
    
    const char* getColor() const override {
        return color.c_str();
    }
    
    double getArea() const override {
        return shape->getArea();
    }
    
    double getPerimeter() const override {
        return shape->getPerimeter();
    }
    
    void printInfo() const override {
        // Get the shape type using dynamic_cast
        if (auto circle = dynamic_cast<Circle*>(shape.get())) {
            std::cout << "Circle (Colored): radius = " << circle->getRadius()
                      << ", area = " << std::fixed << std::setprecision(2) << getArea()
                      << ", perimeter = " << getPerimeter() << ", color = " << color << std::endl;
        }
        else if (auto square = dynamic_cast<Square*>(shape.get())) {
            std::cout << "Square (Colored): side = " << square->getSide()
                      << ", area = " << std::fixed << std::setprecision(2) << getArea()
                      << ", perimeter = " << getPerimeter() << ", color = " << color << std::endl;
        }
        else if (auto rectangle = dynamic_cast<Rectangle*>(shape.get())) {
            std::cout << "Rectangle (Colored): width = " << rectangle->getWidth() 
                      << ", height = " << rectangle->getHeight()
                      << ", area = " << std::fixed << std::setprecision(2) << getArea()
                      << ", perimeter = " << getPerimeter() << ", color = " << color << std::endl;
        }
        else if (auto hexagon = dynamic_cast<Hexagon*>(shape.get())) {
            std::cout << "Hexagon (Colored): side = " << hexagon->getSide()
                      << ", area = " << std::fixed << std::setprecision(2) << getArea()
                      << ", perimeter = " << getPerimeter() << ", color = " << color << std::endl;
        }
        else if (auto triangle = dynamic_cast<Triangle*>(shape.get())) {
            std::cout << "Triangle (Colored): sides = " << triangle->getSideA() << ", " 
                      << triangle->getSideB() << ", " << triangle->getSideC()
                      << ", area = " << std::fixed << std::setprecision(2) << getArea()
                      << ", perimeter = " << getPerimeter() << ", color = " << color << std::endl;
        }
        else if (auto ellipse = dynamic_cast<Ellipse*>(shape.get())) {
            std::cout << "Ellipse (Colored): semi-major = " << ellipse->getSemiMajor() 
                      << ", semi-minor = " << ellipse->getSemiMinor()
                      << ", area = " << std::fixed << std::setprecision(2) << getArea()
                      << ", perimeter = " << getPerimeter() << ", color = " << color << std::endl;
        }
        else if (auto pentagon = dynamic_cast<Pentagon*>(shape.get())) {
            std::cout << "Pentagon (Colored): side = " << pentagon->getSide()
                      << ", area = " << std::fixed << std::setprecision(2) << getArea()
                      << ", perimeter = " << getPerimeter() << ", color = " << color << std::endl;
        }
        else if (auto trapezoid = dynamic_cast<Trapezoid*>(shape.get())) {
            std::cout << "Trapezoid (Colored): base1 = " << trapezoid->getBase1() 
                      << ", base2 = " << trapezoid->getBase2() << ", height = " << trapezoid->getHeight()
                      << ", area = " << std::fixed << std::setprecision(2) << getArea()
                      << ", perimeter = " << getPerimeter() << ", color = " << color << std::endl;
        }
        else if (auto parallelogram = dynamic_cast<Parallelogram*>(shape.get())) {
            std::cout << "Parallelogram (Colored): base = " << parallelogram->getBase() 
                      << ", side = " << parallelogram->getSide() << ", height = " << parallelogram->getHeight()
                      << ", area = " << std::fixed << std::setprecision(2) << getArea()
                      << ", perimeter = " << getPerimeter() << ", color = " << color << std::endl;
        }
    }
};

// Function to demonstrate RTTI with dynamic_cast
void analyzeShapes(const std::vector<std::unique_ptr<Shape>>& shapes) {
    std::cout << "\n--- Анализ фигурок с использованием RTTI ---" << std::endl;
    
    for (size_t i = 0; i < shapes.size(); ++i) {
        std::cout << "Фигура " << i + 1 << ": ";
        
        if (auto coloredShape = dynamic_cast<ColoredShape*>(shapes[i].get())) {
            std::cout << "Colored Shape with color: " << coloredShape->getColor() << std::endl;
        }
        else if (dynamic_cast<Circle*>(shapes[i].get())) {
            std::cout << "Circle" << std::endl;
        }
        else if (dynamic_cast<Square*>(shapes[i].get())) {
            std::cout << "Square" << std::endl;
        }
        else if (dynamic_cast<Rectangle*>(shapes[i].get())) {
            std::cout << "Rectangle" << std::endl;
        }
        else if (dynamic_cast<Triangle*>(shapes[i].get())) {
            std::cout << "Triangle" << std::endl;
        }
        else if (dynamic_cast<Hexagon*>(shapes[i].get())) {
            std::cout << "Hexagon" << std::endl;
        }
        else if (dynamic_cast<Pentagon*>(shapes[i].get())) {
            std::cout << "Pentagon" << std::endl;
        }
        else if (dynamic_cast<Ellipse*>(shapes[i].get())) {
            std::cout << "Ellipse" << std::endl;
        }
        else if (dynamic_cast<Trapezoid*>(shapes[i].get())) {
            std::cout << "Trapezoid" << std::endl;
        }
        else if (dynamic_cast<Parallelogram*>(shapes[i].get())) {
            std::cout << "Parallelogram" << std::endl;
        }
        else {
            std::cout << "Unknown shape type" << std::endl;
        }
    }
}

int main() {
    // Create vector of shapes using smart pointers
    std::vector<std::unique_ptr<Shape>> shapes;
    
    // Add shapes as specified in the requirements
    shapes.push_back(std::make_unique<Circle>(5.0));
    shapes.push_back(std::make_unique<Square>(4.0));
    shapes.push_back(std::make_unique<Rectangle>(3.0, 6.0));
    shapes.push_back(std::make_unique<ColoredShape>(std::make_unique<Hexagon>(2.0), "red"));
    
    //Add additional shapes to demonstrate the system
    shapes.push_back(std::make_unique<Triangle>(3.0, 4.0, 5.0));
    shapes.push_back(std::make_unique<ColoredShape>(std::make_unique<Circle>(3.0), "blue"));
    shapes.push_back(std::make_unique<Ellipse>(4.0, 2.0));
    shapes.push_back(std::make_unique<Pentagon>(3.0));
    shapes.push_back(std::make_unique<Trapezoid>(5.0, 3.0, 2.0));
    shapes.push_back(std::make_unique<ColoredShape>(std::make_unique<Square>(2.5), "green"));
    shapes.push_back(std::make_unique<Parallelogram>(4.0, 3.0, 2.5));
    
    std::cout << "=== Геом фигурки ===" << std::endl;
    std::cout << "\n--- Инфо о всех фигурках ---" << std::endl;
    
    // Display all shapes using polymorphism
    for (const auto& shape : shapes) {
        shape->printInfo();
    }
    
    // Demonstrate RTTI usage
    analyzeShapes(shapes);
    
    std::cout << "\n--- Сведения ---" << std::endl;
    std::cout << "Всего фигурок: " << shapes.size() << std::endl;
    
    double totalArea = 0;
    double totalPerimeter = 0;
    
    for (const auto& shape : shapes) {
        totalArea += shape->getArea();
        totalPerimeter += shape->getPerimeter();
    }
    
    std::cout << "Общая площадь: " << std::fixed << std::setprecision(2) << totalArea << std::endl;
    std::cout << "Общий периметр: " << totalPerimeter << std::endl;
    
    return 0;
}
