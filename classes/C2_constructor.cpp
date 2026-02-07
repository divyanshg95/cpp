#include<iostream>

using namespace std;

// constructors 
// a class can include a special function called its constructor, which is automatically called whenever a new object of this class is created, allowing the class to initialize member variables or allocate storage.

// This constructor function is declared just like a regular member function, but with a name that matches the class name and without any return type; not even void.

class Rectangle {
    int height, width;

    public:
    Rectangle();
    Rectangle(int,int);
    int area() {return height * width;}
};

// constructor 

Rectangle::Rectangle(int a, int b) {
    height = a;
    width = b;
}


// Like any other function, a constructor can also be overloaded with different versions taking different parameters: with a different number of parameters and/or parameters of different types.

// Default constructor 
// The default constructor is the constructor that takes no parameters, and it is special because it is called when an object is declared but is not initialized with any arguments.
// By default the default constructor is created by compiler if no constructor is defined in the class. However, if any constructor is defined, compiler does not create default constructor. So if we need default constructor we have to explicitly define it.

Rectangle::Rectangle() {
    height = 0;
    width = 0;
}


// In the example above, the default constructor is called for rectb. Note how rectb is not even constructed with an empty set of parentheses - in fact, empty parentheses cannot be used to call the default constructor:

// 1
// 2
// Rectangle rectb;   // ok, default constructor called
// Rectangle rectc(); // oops, default constructor NOT called 

// This is because the empty set of parentheses would make of rectc a function declaration instead of an object declaration: It would be a function that takes no arguments and returns a value of type Rectangle.


int main() {
    Rectangle recta(1,3);
    Rectangle rectb(2,3);
    Rectangle rectc;
    cout << "Area " << recta.area() << endl;
    cout << "Area " << rectb.area() << endl;
    cout << "Area " << rectc.area() << endl;

    return 0;
}
