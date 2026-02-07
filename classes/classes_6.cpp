#include<iostream>
using namespace std;

// Special member functions are member functions that are implicitly defined as member of classes under certain circumstances.

// Member function	typical form for class C:
// Default constructor	C::C();
// Destructor	C::~C();
// Copy constructor	C::C (const C&);
// Copy assignment	C& operator= (const C&);
// Move constructor	C::C (C&&);
// Move assignment	C& operator= (C&&);


// Default constructor 
// The default constructor is the constructor called when objects of a class are declared, but are not initialized with any arguments.
// tf a class definition has no constructors, the compiler assumes the class to have an implicitly defined default constructor
// But as soon as a class has some constructor taking any number of parameters explicitly declared, the compiler no longer provides an implicit default constructor, and no longer allows the declaration of new objects of that class without arguments. 


// Destructor 
// Destructors fulfill the opposite functionality of constructors: They are responsible for the necessary cleanup needed by a class when its lifetime ends. The classes we have defined in previous chapters did not allocate any resource and thus did not really require any clean up.

class Example {
    string * mystring; 
    public:
    // Default constructor
    Example(): mystring(nullptr) {}
    // Explicit Constructor
    Example(const string& s): mystring(new string(s)) {}
    Example(Example & e) {
        cout << "Copy Constructor Called" << endl;
        mystring = new string;
        if (e.mystring) 
            *mystring = *(e.mystring);
    }
    ~Example() {delete mystring; mystring = nullptr;}
    void print() {
        if (mystring == nullptr)
            cout << "No Value Allocated" << endl;
        else 
            cout << *mystring << endl;
    } 

};

// Copy Constructor 
// When an object is passed a named object of its own type as argument, its copy constructor is invoked in order to construct a copy.

// A copy constructor is a constructor whose first parameter is of type reference to the class itself (possibly const qualified) and which can be invoked with a single argument of this type. For example, for a class MyClass, the copy constructor may have the following signature:

// MyClass::MyClass (const MyClass&);

//If a class has no custom copy nor move constructors (or assignments) defined, an implicit copy constructor is provided.
//This default copy constructor may suit the needs of many classes. But shallow copies only copy the members of the class themselves, and this is probably not what we expect for classes like class Example4 we defined above, because it contains pointers of which it handles its storage. For that class, performing a shallow copy means that the pointer value is copied, but not the content itself; This means that both objects (the copy and the original) would be sharing a single string object (they would both be pointing to the same object), and at some point (on destruction) both objects would try to delete the same block of memory, probably causing the program to crash on runtime. 


int main() {
    Example* s1, * s2;
    s1 = new Example();
    s2 = new Example("Hello");

    Example e1;
    Example e2("Bye");

    Example e3= e1;

    s1->print();
    s2->print();
    e1.print();
    e2.print();
    return 0;

}