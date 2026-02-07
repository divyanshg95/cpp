
// Polymorphism
// One of the key features of class inheritance is that a pointer to a derived class is type-compatible with a pointer to its base class.
// Polymorphism is the art of taking advantage of this simple but powerful and versatile feature.


//Function main declares two pointers to Polygon (named ppoly1 and ppoly2). These are assigned the addresses of rect and trgl, respectively, which are objects of type Rectangle and Triangle. Such assignments are valid, since both Rectangle and Triangle are classes derived from Polygon.

//Dereferencing ppoly1 and ppoly2 (with ppoly1-> and ppoly2->) is valid and allows us to access the members of their pointed objects. For example, the following two statements would be equivalent in the previous example:


//ppoly1->set_values (4,5);
//rect.set_values (4,5);

//But because the type of both ppoly1 and ppoly2 is pointer to Polygon (and not pointer to Rectangle nor pointer to Triangle), only the members inherited from Polygon can be accessed, and not those of the derived classes Rectangle and Triangle. That is why the program above accesses the area members of both objects using rect and trgl directly, instead of the pointers; the pointers to the base class cannot access the area members.

//Member area could have been accessed with the pointers to Polygon if area were a member of Polygon instead of a member of its derived classes, but the problem is that Rectangle and Triangle implement different versions of area, therefore there is not a single common version that could be implemented in the base class.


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
        string virtual name() {
            return "Polygon";
        }
};

class Rectangle : public Polygon {
    public:
        float area() {
            return height * base;
        }
        string name() {
            return "Rectange";
        }
};

class Tringle: public Polygon {
    public:
        float area() {
            return height * base / 2;
        }
        string name() {
            return "Tringle";
        }
};

int main() {
    Polygon *p1, *p2;
    Rectangle r1;
    Tringle t1;
    p1 = &r1;
    p2 = &t1;

    p1->set_values(10,20);
    p2->set_values(10,20);


    // method in parent accessed with parent pointer
    cout << "p1 name " <<p1->name() << endl;
    cout << "p2 name " <<p2->name() << endl;

    // method also in class accessed with object reference 
    cout << "r1 name " <<r1.name() << endl;
    cout << "r2 name " <<t1.name() << endl;

    // method only in drived classes 
    cout << "r1 area " <<r1.area() << endl;
    cout << "r2 area " <<t1.area() << endl;


    return 0;

}

// The member function area has been declared as virtual in the base class because it is later redefined in each of the derived classes. Non-virtual members can also be redefined in derived classes, but non-virtual members of derived classes cannot be accessed through a reference of the base class: i.e., if virtual is removed from the declaration of area in the example above, all three calls to area would return zero, because in all cases, the version of the base class would have been called instead.

// Therefore, essentially, what the virtual keyword does is to allow a member of a derived class with the same name as one in the base class to be appropriately called from a pointer, and more precisely when the type of the pointer is a pointer to the base class that is pointing to an object of the derived class, as in the above example.

// A class that declares or inherits a virtual function is called a polymorphic class.

// Note that despite of the virtuality of one of its members, Polygon was a regular class, of which even an object was instantiated (poly), with its own definition of member area that always returns 0.