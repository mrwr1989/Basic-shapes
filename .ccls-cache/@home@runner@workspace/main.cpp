#include <iostream>
#include <string>
#include <cmath>
using namespace std;

// =============================================================
//                     BasicShape (Abstract)
// =============================================================
class BasicShape {
private:
    double area;
    string name;

public:
    // Getters and setters
    void setArea(double a) { area = a; }
    double getArea() const { return area; }

    void setName(const string& n) { name = n; }
    string getName() const { return name; }

    // Pure virtual function
    virtual void calcArea() = 0;

    // Virtual destructor for safety
    virtual ~BasicShape() {}
};


// =============================================================
//                            Circle
// =============================================================
class Circle : public BasicShape {
private:
    double xCenter;
    double yCenter;
    double radius;

public:
    Circle(double x, double y, double r, string n = "Circle")
        : xCenter(x), yCenter(y), radius(r)
    {
        setName(n);    // store shape name in BasicShape
        calcArea();    // compute and store area
    }

    // calcArea override
    void calcArea() override {
        double a = 3.14159 * radius * radius;
        setArea(a);   // store in BasicShape
    }

    // Getters
    double getX() const { return xCenter; }
    double getY() const { return yCenter; }
    double getRadius() const { return radius; }
};


// =============================================================
//                           Rectangle
// =============================================================
class Rectangle : public BasicShape {
private:
    double length;
    double width;

public:
    Rectangle(double l, double w, string n = "Rectangle")
        : length(l), width(w)
    {
        setName(n);
        calcArea();
    }

    void calcArea() override {
        double a = length * width;
        setArea(a);
    }

    // Getters
    double getLength() const { return length; }
    double getWidth() const { return width; }
};


// =============================================================
//                              Square
// =============================================================
class Square : public Rectangle {
private:
    double side;

public:
    Square(double s, string n = "Square")
        : Rectangle(s, s, n), side(s)
    {
        // Override the name again to ensure it's stored properly
        setName(n);
        // calcArea() inherited from Rectangle
    }

    double getSide() const { return side; }
};


// =============================================================
//                               MAIN
// =============================================================
int main() {
    const int SIZE = 5;
    BasicShape* shapes[SIZE];

    // 2 Rectangles
    shapes[0] = new Rectangle(3.0, 6.0, "RectA");
    shapes[1] = new Rectangle(8.0, 2.0, "RectB");

    // 2 Circles
    shapes[2] = new Circle(0.0, 0.0, 5.0, "CircleA");
    shapes[3] = new Circle(2.0, 4.0, 3.0, "CircleB");

    // 1 Square
    shapes[4] = new Square(4.0, "SquareA");

    // Display all shapes
    cout << "=== Shape List ===" << endl;
    for (int i = 0; i < SIZE; i++) {
        cout << "Shape: " << shapes[i]->getName()
             << " | Area: " << shapes[i]->getArea() << endl;
    }

    // Clean up memory
    for (int i = 0; i < SIZE; i++) {
        delete shapes[i];
    }

    return 0;
}
