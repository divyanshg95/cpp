#include<iostream>

using namespace std;

// classes can contain data members and functions as well 
// An object is an instantiation of a class. In terms of variables, a class would be the type, and an object would be the variable.

// private, public or protected.
// private accessed by class member only, public by anyone, protect by self and derived 
// default access modifier is private 

class Rectangle {
    int height, width;

    public:
    void set_values(int, int);
    int area() {return height * width;}
};

// :: -> scope operator 

void Rectangle::set_values(int height, int width) {
    this->height = height;
    this->width = width;
}

// once a class is declared multiple object of the class can be created 
int main() {
    Rectangle rect;
    rect.set_values(10, 11);
    cout << "Area " << rect.area() << endl;
    return 0;
}
