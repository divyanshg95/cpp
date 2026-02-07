//Classes in C++ can be extended, creating new classes which retain characteristics of the base class. This process, known as inheritance, involves a base class and a derived class: The derived class inherits the members of the base class, on top of which it can add its own members.

// class derived_class_name: public base_class_name
// { /*...*/ };

// The public access specifier may be replaced by any one of the other access specifiers (protected or private). This access specifier limits the most accessible level for the members inherited from the base class: The members with a more accessible level are inherited with this level instead, while the members with an equal or more restrictive access level keep their restrictive level in the derived class.







#include<iostream>
using namespace std;

class Polygon {
    protected: 
        int height, base;
    public:
        void set_values(int a, int b) {
            height = a;
            base = b;
        }
};

class Rectangle:public Polygon {
    public:
        float area() {
            return height * base;
        }
};

class Tringle:public Polygon {
    public:
        float area() {
            return height * base / 2;
        }
};

int main() {
    Rectangle r1;
    Tringle t1;
    r1.set_values(10,12);
    t1.set_values(12,14);

    cout << "Rectange Area " << r1.area() << endl;
    cout << "Tringle Area " << t1.area() << endl;

    return 0;
}
