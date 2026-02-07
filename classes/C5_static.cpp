#include <iostream>
using namespace std;



// statics variable - directly declared in class scope, but defined outside the scope 
// Classes can also have static member functions. These represent the same: members of a class that are common to all object of that class, acting exactly as non-member functions but being accessed like members of the class. Because they are like non-member functions, they cannot access non-static members of the class (neither member variables nor member functions). They neither can use the keyword this.


// const static members can be initialized inside the class definition itself. However, for other static members, initialization must be done outside the class definition.

class MyClass {
private:
    static int count;           // Declaration
    static string name;         // Declaration
    int instanceVar;

public:
    // Constructor
    MyClass(int val) : instanceVar(val) {
        count++;
    }

    // Static method
    static void displayCount() {
        cout << "Count: " << count << endl;
        // cout << instanceVar; // ERROR: Can't access instance variables
    }

    static string getName() {
        return name;
    }

    void displayInstance() {
        cout << "Instance Var: " << instanceVar << endl;
    }
};

// Method 1: Initialize outside class
int MyClass::count = 0;
string MyClass::name = "MyClass";

int main() {
    // Access static members via class name
    cout << "Initial " << MyClass::getName() << endl;
    MyClass::displayCount();

    // Create objects
    MyClass obj1(10);
    MyClass obj2(20);

    // Access static method via class name
    MyClass::displayCount();  // Output: Count: 2

    // Can also access via object (not recommended)
    obj1.displayCount();      // Output: Count: 2
    obj2.displayCount();      // Output: Count: 2

    obj1.displayInstance();   // Output: Instance Var: 10
    obj2.displayInstance();   // Output: Instance Var: 20

    return 0;
}

// Additional example: Different ways to initialize static members

class Counter {
private:
    static int value;           // Declaration
    static double pi;           // Declaration
    static const int MAX = 100; // In-class initialization (const only)

public:
    Counter() { value++; }
    
    static void show() {
        cout << "Value: " << value << ", Pi: " << pi << ", Max: " << MAX << endl;
    }
};

// Method 2: Initialize with values
int Counter::value = 0;
double Counter::pi = 3.14159;

class Config {
public:
    static int timeout;
    static bool debug;
};

// Method 3: Default initialization (uses default constructor)
int Config::timeout;      // Initializes to 0
bool Config::debug;       // Initializes to false

int main2() {
    cout << "\n--- Static Member Initialization Examples ---\n";
    
    Counter c1, c2, c3;
    Counter::show();  // Value: 3, Pi: 3.14159, Max: 100
    
    cout << "Config timeout: " << Config::timeout << endl;  // 0
    cout << "Config debug: " << Config::debug << endl;      // 0 (false)
    
    Config::timeout = 5000;
    cout << "Updated timeout: " << Config::timeout << endl; // 5000
    
    return 0;
}