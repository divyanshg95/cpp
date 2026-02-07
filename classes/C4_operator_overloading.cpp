#include<iostream>

using namespace std; 



// Operator overloading 
// type operator sign (parameters) { /*... body ...*/ }
// above is the signature for operator overloading 


// the keyword this represents a pointer to the object whose member function is being executed

// Some times it looks confusing weather return a new object in case of operator overloading or return the reference to current object. It depends on the operator and the use case. For example in case of + operator its better to return a new object, whereas in case of = operator its better to return reference to current object.

// For detailed discussion refer exaplation given at bottom


class Cordinates {
    public:
    int x, y;
    static int VALUE;
    Cordinates() {x = 0; y =0; Cordinates::VALUE = 10;}
    Cordinates(int x, int y): x(x), y(y) { Cordinates::VALUE = 10;}
    Cordinates operator + (Cordinates &);
};

Cordinates Cordinates::operator+(Cordinates & other) {
    Cordinates temp;
    temp.x = this->x + other.x;
    temp.y = this->y + other.y;
    return temp;
    

    // Better way - direct construction
    // return Cordinates(x + other.x, y + other.y);
}

// notice this overloading was not even declated outside 
Cordinates operator - (Cordinates & lhs, Cordinates &rhs) {
    Cordinates temp;
    temp.x = lhs.x - rhs.x;
    temp.y = lhs.y - rhs.y;
    return temp;
}

// definition of the static member declared inside the class
int Cordinates::VALUE = 0;

int main() {
    Cordinates c1(1,2);
    Cordinates c2(2,4);
    Cordinates result1, result2;

    result1 = c1 + c2;
    result2 = c1 - c2;

    cout << "c1 + c2, x: " << result1.x << ", y: "<< result1.y << endl;
    cout << "c1 - c2, x: " << result2.x << ", y: "<< result2.y<< endl;

    cout << "Value " << Cordinates::VALUE << endl;

    return 0;
}








/*

OPERATOR OVERLOADING - STANDARD PRACTICES

Issues with Current Code:

1. Parameter should be const
Cordinates operator+(Cordinates & other)  // ❌ Non-const

Should be:
Cordinates operator+(const Cordinates& other) const  // ✅ Both const

- The parameter should be const because you're not modifying other
- The method should be const because you're not modifying this

2. Can be written more concisely
// Current way - verbose
Cordinates temp;
temp.x = this->x + other.x;
temp.y = this->y + other.y;
return temp;

// Better way - direct construction
return Cordinates(x + other.x, y + other.y);

---

What to Return for Different Operators:

Operator Type                      | Return Type               | Example
Arithmetic (+, -, *, /)           | New object by value       | Cordinates operator+(const Cordinates& other) const;
Compound assignment (+=, -=)      | Reference to *this        | Cordinates& operator+=(const Cordinates& other);
Assignment (=)                    | Reference to *this        | Cordinates& operator=(const Cordinates& other);
Comparison (==, !=, <)            | bool                      | bool operator==(const Cordinates& other) const;
Prefix increment (++x)            | Reference to *this        | Cordinates& operator++();
Postfix increment (x++)           | New object by value       | Cordinates operator++(int);
Stream operators (<<, >>)         | Stream reference          | friend ostream& operator<<(ostream& os, const Cordinates& c);

---

Standard Implementation Examples:

// 1. Arithmetic operator - returns NEW object
Cordinates operator+(const Cordinates& other) const {
    return Cordinates(x + other.x, y + other.y);
}

// 2. Compound assignment - returns reference to *this
Cordinates& operator+=(const Cordinates& other) {
    x += other.x;
    y += other.y;
    return *this;  // Return reference to self
}

// 3. Assignment operator - returns reference to *this
Cordinates& operator=(const Cordinates& other) {
    if (this != &other) {  // Self-assignment check
        x = other.x;
        y = other.y;
    }
    return *this;
}

// 4. Comparison - returns bool
bool operator==(const Cordinates& other) const {
    return (x == other.x && y == other.y);
}

// 5. Stream output - friend function
friend ostream& operator<<(ostream& os, const Cordinates& c) {
    os << "(" << c.x << ", " << c.y << ")";
    return os;  // Return stream reference for chaining
}

---

Answer to Questions:

Q: Is this standard?
Almost, but missing const qualifiers.

Q: Do we generally return new objects?
- For arithmetic operators (+, -, *, /): YES, return new object
- For compound assignments (+=, -=): NO, return reference to *this
- For comparisons (==, <): NO, return bool

The key principle: Don't modify operands in arithmetic operators, create and return a new result.

*/




