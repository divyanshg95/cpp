#include<iostream>

using namespace std;

// class template 
//template<class T> - instead of class keyword we can also use typename keyword, typename is prefered in modern C++
template<typename T>
class mypair {
    T values[2];
    public:
    mypair(T first, T second) {
        values[0] = first;
        values[1] = second;
    }
    void print() {
        cout << "(" << values[0] << ", " << values[1] << ")" << endl;
    }
    T getMax();
};

// TODO: Template specialisation - For specific type the template can be reimplemented 

// notice how a function is defined outside the class 
template<class T>
T mypair<T>::getMax(){
    return max(values[0], values[1]);
}




int main() {
    mypair<int> p1(10,20);
    mypair<double> p2(20.0923,30.2344);

    p1.print();
    p2.print();

    cout << "p1 max " << p1.getMax() << endl;
    cout << "p2 max " << p2.getMax() << endl;

    return 0;
}


// Template class with multiple type variables
// template<class T, class U>
template<typename T, typename U>
class mypair2 {
    T first;
    U second;
    public:
    mypair2(T f, U s) : first(f), second(s) {}
    void print() {
        cout << "(" << first << ", " << second << ")" << endl;
    }
};

// Example usage
mypair2<int, double> p3(5, 3.14);
p3.print();

mypair2<string, int> p4("Age", 25);
p4.print();