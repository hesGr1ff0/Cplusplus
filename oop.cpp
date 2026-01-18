#include <iostream>
#include <vector> // Why including vector
using namespace std; //What is this std stuff?

class Shape {// Shape is an abstract class with pure virtual function area()
protected: // What is protected?
    string name;

public://What is this structure all about?
    Shape(string n) : name(n) {}
    virtual double area() const = 0;
    virtual void describe() const {
        cout << "I am a shape called " << name << endl;//What is this buffering issue
    }
};

class Rectangle : public Shape {// Class inheriting from the Shape Class.
private://Encapsulation Data members like width and height and radius are private
    double width;
    double height;

public:
    Rectangle(double w, double h)
        : Shape("Rectangle"), width(w), height(h)
{}

    double area() const override { // What is const override
        return width * height;
    }
};

class Circle : public Shape { //This is inheritance. 
private:
    double radius;

public:
    Circle(double r)
        : Shape("Circle"), radius(r) {}

    double area() const override {
        return 3.14159 * radius * radius;
    }
};

class ShapePrinter {
public:
    void print(const Shape& s) { // What is the ampersand for? 
        s.describe();
        cout << "Area: " << s.area() << endl;
    }
};

int main() {
    vector<Shape*> shapes; // What is the asteriks for ?

    shapes.push_back(new Rectangle(4, 5)); // Is push back part of the freakin vector library
    shapes.push_back(new Circle(3));

    ShapePrinter printer;

    for (Shape* s : shapes) {
        printer.print(*s);
        cout << endl;
    }

    for (Shape* s : shapes) {
        delete s;
    }

    return 0;

}