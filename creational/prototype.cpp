#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

using namespace std;

// Prototype Interface
class Shape {
protected:
    string color;
    int x;
    int y;
    
public:
    Shape() : x(0), y(0) {}
    Shape(const Shape& source) : color(source.color), x(source.x), y(source.y) {}
    virtual ~Shape() = default;
    
    virtual unique_ptr<Shape> clone() const = 0;
    virtual void draw() const = 0;
    
    void setColor(const string& c) { color = c; }
    void setPosition(int px, int py) { x = px; y = py; }
    
    string getColor() const { return color; }
    int getX() const { return x; }
    int getY() const { return y; }
};

// Concrete Prototypes
class Circle : public Shape {
private:
    int radius;
    
public:
    Circle() : radius(10) {}
    Circle(const Circle& source) : Shape(source), radius(source.radius) {}
    
    void setRadius(int r) { radius = r; }
    
    unique_ptr<Shape> clone() const override {
        return make_unique<Circle>(*this);
    }
    
    void draw() const override {
        cout << "Circle [Color: " << color 
             << ", Position: (" << x << "," << y << ")"
             << ", Radius: " << radius << "]" << endl;
    }
};

class Rectangle : public Shape {
private:
    int width;
    int height;
    
public:
    Rectangle() : width(20), height(10) {}
    Rectangle(const Rectangle& source) : Shape(source), 
        width(source.width), height(source.height) {}
    
    void setDimensions(int w, int h) { width = w; height = h; }
    
    unique_ptr<Shape> clone() const override {
        return make_unique<Rectangle>(*this);
    }
    
    void draw() const override {
        cout << "Rectangle [Color: " << color 
             << ", Position: (" << x << "," << y << ")"
             << ", Dimensions: " << width << "x" << height << "]" << endl;
    }
};

// Prototype Registry
class ShapeRegistry {
private:
    unordered_map<string, unique_ptr<Shape>> prototypes;
    
public:
    void addPrototype(const string& key, unique_ptr<Shape> prototype) {
        prototypes[key] = move(prototype);
    }
    
    unique_ptr<Shape> createShape(const string& key) {
        auto it = prototypes.find(key);
        if (it != prototypes.end()) {
            return it->second->clone();
        }
        return nullptr;
    }
};

int main() {
    cout << "=== Prototype Pattern ===" << endl << endl;
    
    // Create prototype registry
    ShapeRegistry registry;
    
    // Register prototypes
    auto circleProto = make_unique<Circle>();
    circleProto->setColor("Red");
    registry.addPrototype("circle", move(circleProto));
    
    auto rectProto = make_unique<Rectangle>();
    rectProto->setColor("Blue");
    registry.addPrototype("rectangle", move(rectProto));
    
    // Clone and customize
    cout << "Creating shapes by cloning prototypes:\n" << endl;
    
    auto circle1 = registry.createShape("circle");
    circle1->setPosition(10, 20);
    circle1->draw();
    
    auto circle2 = registry.createShape("circle");
    circle2->setPosition(50, 60);
    circle2->setColor("Green");
    circle2->draw();
    
    auto rect1 = registry.createShape("rectangle");
    rect1->setPosition(100, 150);
    rect1->draw();
    
    auto rect2 = registry.createShape("rectangle");
    rect2->setPosition(200, 250);
    rect2->setColor("Yellow");
    rect2->draw();
    
    cout << "\nAll shapes created from cloned prototypes!" << endl;
    
    return 0;
}
