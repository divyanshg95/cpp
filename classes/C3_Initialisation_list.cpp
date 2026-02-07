#include<iostream>
#include<cmath>

using namespace std; 

// SUMMARY:
// 1. Constructor Initialization List: Used to initialize member objects, especially when they lack default constructors
// 2. Member Objects: Objects of other classes as class members must be initialized via initialization list if no default constructor exists
// 3. Mandatory Cases: Required for members with no default constructor, const members, or reference members
// 4. Object Pointers: Objects can be accessed via pointers (stack objects use &, heap objects use new)
// 5. 'this' Keyword: Used for parameter conflicts, method chaining, passing current object, and object comparison


// Context: Here are mostly discussing about the cases where member is an object of another class. So here we will see how to initialize such members using constructor initialisation list and we will also see why its important to use constructor initialisation list in such cases.

// For members of fundamental types, it makes no difference which of the ways above the constructor is defined, because they are not initialized by default, but for member objects (those whose type is a class,), if we want them be to initialised using any specific parameterised constructor then we must mention that in initialisation list, otherwise for their creation default constructor will be called.

//Details
// it is not strictly required for every object-type member to be initialized in the initialization list, but there are three specific scenarios where it is mandatory.

// Even when it isn't mandatory, using the initialization list is considered a "best practice" for performance reasons.

// 1. When it is Mandatory
// You must use the initialization list if the member variable:

// Has no default constructor: If the class of the member variable requires arguments to be created (e.g., ClassB(int x)), the compiler won't know how to build it automatically.

// Is a const member: Constant variables must be initialized when they are created; they cannot be assigned a value later inside the constructor body.

// Is a reference (&): Like constants, references must be bound to an object at the moment of creation.




// Default-constructing all members of a class may or may always not be convenient: in some cases, this is a waste (when the member is then reinitialized in the constructor), but in some other cases, default-construction is not even possible (when the class does not have a default constructor). In these cases, members shall be initialized in the member initialization list 

// In this example, class Cylinder has a member object whose type is another class (base's type is Circle). Because objects of class Circle can only be constructed with a parameter, Cylinder's constructor needs to call base's constructor, and the only way to do this is in the member initializer list.


// Object pointers 
// Object can be pointed using pointers 

class Circle {
    int radius;
    public:
    Circle(int r) {    radius = r;  }
    float area() { return radius * radius * 3.14;}
};

class Cylender{
    int hight;
    Circle b;
    public:
    // Notice that Circle does not have any defult constructor. That's why it must be initialized using constructor initialisation list.
    Cylender(int r, int height): b(r), hight(height) {}
    // In above example

    float area() { return b.area() * hight ;}
};

int main() {
    Cylender foo(10, 20);
    cout << "foo's volume " << foo.area() << endl;

    Cylender *bar, *baz, *bash; 

    bar = & foo;
    baz = new Cylender(10,20);
    //bash = new Cylender[2]; - Cylender should have default constructor to support this 

    cout << "*bar area " << bar->area() << endl;
    cout << " baz area " << baz->area() << endl;

    delete baz;

    return 0; 


}

/*

WHEN TO USE 'this' KEYWORD:

1. Parameter name CONFLICTS with member variable name

class Student {
    string name;
    int age;
    public:
    // Parameter 'name' conflicts with member 'name'
    Student(string name, int age) {
        this->name = name;    // this->name is member, name is parameter
        this->age = age;
    }
};

Without this, compiler gets confused which one you mean.
---

2. Return reference to current object (method chaining)

class Builder {
    string result;
    public:
    Builder& add(string text) {
        result += text;
        return *this;  // Return reference to current object
    }
};

// Usage: chaining method calls
Builder b;
b.add("Hello").add(" ").add("World");

---

3. Pass current object to another function

class MyClass {
    public:
    void printThis() {
        printObject(this);  // Pass pointer to current object
    }
    
    private:
    void printObject(MyClass* obj) {
        cout << "Object address: " << obj << endl;
    }
};

---

4. Comparing objects

class Node {
    public:
    bool isSame(Node* other) {
        return this == other;  // Check if same object
    }
};

---

5. For clarity (optional but good practice)

class Circle {
    int radius;
    public:
    Circle(int r) {
        this->radius = r;  // Explicitly shows 'radius' is a member
    }
};

---

SUMMARY:

Use case                           | Example
Parameter/member name conflict     | this->name = name;
Return current object reference    | return *this;
Pass current object                | function(this);
Compare objects                    | this == other
For clarity/readability            | Always optional but good practice

Most common: Using this when parameter and member have the same name (like in constructors).

*/

