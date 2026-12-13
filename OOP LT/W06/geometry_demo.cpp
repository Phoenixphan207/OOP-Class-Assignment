#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <vector>

constexpr double PI = 3.14159265358979323846;

class Point {
private:
    double x{0.0};
    double y{0.0};

public:
    Point() = default;
    Point(double xVal, double yVal) : x(xVal), y(yVal) {}

    double getX() const { return x; }
    double getY() const { return y; }

    void translate(double dx, double dy) {
        x += dx;
        y += dy;
    }

    double distanceTo(const Point& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    void print() const {
        std::cout << "(" << x << ", " << y << ")";
    }
};

// --- CACH 1: KE THUA (THIET KE CHUA HOP LY) ---
class BadTriangle : public Point {
private:
    Point p2;
    Point p3;

public:
    BadTriangle(const Point& a, const Point& b, const Point& c)
        : Point(a), p2(b), p3(c) {}

    void translateAll(double dx, double dy) {
        Point::translate(dx, dy);
        p2.translate(dx, dy);
        p3.translate(dx, dy);
    }

    void describe() const {
        std::cout << "[Inheritance] BadTriangle vertices: ";
        Point::print();
        std::cout << ", ";
        p2.print();
        std::cout << ", ";
        p3.print();
        std::cout << "\n";
    }
};

// --- CACH 2: COMPOSITION (THIET KE CHUAN HAS-A) ---
class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual void translate(double dx, double dy) = 0;
    virtual void describe() const = 0;
};

class Circle : public Shape {
private:
    Point center;
    double radius{0.0};

public:
    Circle(const Point& c, double r) : center(c), radius(r) {}

    double area() const override { return PI * radius * radius; }

    void translate(double dx, double dy) override {
        center.translate(dx, dy);
    }

    void describe() const override {
        std::cout << "[Composition] Circle center=";
        center.print();
        std::cout << ", r=" << radius << ", area=" << area() << "\n";
    }
};

class Square : public Shape {
private:
    Point topLeft;
    double side{0.0};

public:
    Square(const Point& tl, double s) : topLeft(tl), side(s) {}

    double area() const override { return side * side; }

    void translate(double dx, double dy) override {
        topLeft.translate(dx, dy);
    }

    void describe() const override {
        std::cout << "[Composition] Square topLeft=";
        topLeft.print();
        std::cout << ", side=" << side << ", area=" << area() << "\n";
    }
};

class Triangle : public Shape {
private:
    std::array<Point, 3> vertices;

public:
    Triangle(const Point& a, const Point& b, const Point& c)
        : vertices{a, b, c} {}

    double area() const override {
        double a = vertices[0].distanceTo(vertices[1]);
        double b = vertices[1].distanceTo(vertices[2]);
        double c = vertices[2].distanceTo(vertices[0]);
        double s = (a + b + c) / 2.0;
        return std::sqrt(s * (s - a) * (s - b) * (s - c));
    }

    void translate(double dx, double dy) override {
        for (Point& v : vertices) {
            v.translate(dx, dy);
        }
    }

    void describe() const override {
        std::cout << "[Composition] Triangle vertices: ";
        for (std::size_t i = 0; i < vertices.size(); ++i) {
            vertices[i].print();
            if (i + 1 < vertices.size()) {
                std::cout << ", ";
            }
        }
        std::cout << ", area=" << area() << "\n";
    }
};

int main() {
    std::cout << "Nguyen Duc Phat - 25120118\n";
    std::cout << std::fixed << std::setprecision(2);

    BadTriangle badTri(Point(0, 0), Point(4, 0), Point(0, 3));
    badTri.translate(2, 1); // Loi tiem an: chi tinh tien dinh 1!
    std::cout << "After calling inherited Point::translate(2, 1):\n";
    badTri.describe();

    std::cout << "\n--- Composition Demo ---\n";
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(Point(1, 2), 5.0));
    shapes.push_back(std::make_unique<Square>(Point(0, 0), 4.0));
    shapes.push_back(std::make_unique<Triangle>(Point(0, 0), Point(4, 0), Point(0, 3)));

    for (const auto& shape : shapes) {
        shape->translate(2.0, 1.0);
        shape->describe();
    }

    return 0;
}