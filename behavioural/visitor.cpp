#include <iostream>
#include <vector>
#include <memory>
#include <cmath>

using namespace std;

// Forward declarations
class Circle;
class Rectangle;
class Triangle;

// Visitor Interface
class ShapeVisitor {
public:
    virtual ~ShapeVisitor() = default;
    virtual void visit(Circle* circle) = 0;
    virtual void visit(Rectangle* rectangle) = 0;
    virtual void visit(Triangle* triangle) = 0;
};

// Element Interface
class Shape {
public:
    virtual ~Shape() = default;
    virtual void accept(ShapeVisitor* visitor) = 0;
};

// Concrete Elements
class Circle : public Shape {
private:
    double radius;
    
public:
    Circle(double r) : radius(r) {}
    
    double getRadius() const { return radius; }
    
    void accept(ShapeVisitor* visitor) override {
        visitor->visit(this);
    }
};

class Rectangle : public Shape {
private:
    double width;
    double height;
    
public:
    Rectangle(double w, double h) : width(w), height(h) {}
    
    double getWidth() const { return width; }
    double getHeight() const { return height; }
    
    void accept(ShapeVisitor* visitor) override {
        visitor->visit(this);
    }
};

class Triangle : public Shape {
private:
    double base;
    double height;
    
public:
    Triangle(double b, double h) : base(b), height(h) {}
    
    double getBase() const { return base; }
    double getHeight() const { return height; }
    
    void accept(ShapeVisitor* visitor) override {
        visitor->visit(this);
    }
};

// Concrete Visitors
class AreaCalculator : public ShapeVisitor {
private:
    double totalArea;
    
public:
    AreaCalculator() : totalArea(0) {}
    
    void visit(Circle* circle) override {
        double area = 3.14159 * circle->getRadius() * circle->getRadius();
        cout << "Circle area: " << area << endl;
        totalArea += area;
    }
    
    void visit(Rectangle* rectangle) override {
        double area = rectangle->getWidth() * rectangle->getHeight();
        cout << "Rectangle area: " << area << endl;
        totalArea += area;
    }
    
    void visit(Triangle* triangle) override {
        double area = 0.5 * triangle->getBase() * triangle->getHeight();
        cout << "Triangle area: " << area << endl;
        totalArea += area;
    }
    
    double getTotalArea() const { return totalArea; }
};

class PerimeterCalculator : public ShapeVisitor {
public:
    void visit(Circle* circle) override {
        double perimeter = 2 * 3.14159 * circle->getRadius();
        cout << "Circle perimeter: " << perimeter << endl;
    }
    
    void visit(Rectangle* rectangle) override {
        double perimeter = 2 * (rectangle->getWidth() + rectangle->getHeight());
        cout << "Rectangle perimeter: " << perimeter << endl;
    }
    
    void visit(Triangle* triangle) override {
        // Assuming equilateral triangle for simplicity
        double side = triangle->getBase();
        double perimeter = 3 * side;
        cout << "Triangle perimeter (approximate): " << perimeter << endl;
    }
};

class ShapeDrawer : public ShapeVisitor {
public:
    void visit(Circle* circle) override {
        cout << "Drawing Circle with radius " << circle->getRadius() << endl;
    }
    
    void visit(Rectangle* rectangle) override {
        cout << "Drawing Rectangle " << rectangle->getWidth() 
             << "x" << rectangle->getHeight() << endl;
    }
    
    void visit(Triangle* triangle) override {
        cout << "Drawing Triangle with base " << triangle->getBase() 
             << " and height " << triangle->getHeight() << endl;
    }
};

int main() {
    cout << "=== Visitor Pattern ===" << endl << endl;
    
    vector<unique_ptr<Shape>> shapes;
    shapes.push_back(make_unique<Circle>(5.0));
    shapes.push_back(make_unique<Rectangle>(4.0, 6.0));
    shapes.push_back(make_unique<Triangle>(3.0, 4.0));
    
    cout << "=== Calculating Areas ===" << endl;
    AreaCalculator areaCalc;
    for (auto& shape : shapes) {
        shape->accept(&areaCalc);
    }
    cout << "Total area: " << areaCalc.getTotalArea() << endl;
    
    cout << "\n=== Calculating Perimeters ===" << endl;
    PerimeterCalculator perimCalc;
    for (auto& shape : shapes) {
        shape->accept(&perimCalc);
    }
    
    cout << "\n=== Drawing Shapes ===" << endl;
    ShapeDrawer drawer;
    for (auto& shape : shapes) {
        shape->accept(&drawer);
    }
    
    return 0;
}
