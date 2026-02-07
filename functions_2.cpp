#include<iostream>

using namespace std;


void pass_by_value(int a, int b) {
    a = a + 1;
    b = b + 1; 
    cout << "a, b inside the function" << a << ", " << b << endl;    
}

void pass_by_reference(int& x, int& y) {
    ++x;
    ++y;
    cout << "x, y inside the function" << x << ", " << y << endl;    
}

void default_argument(int x = 15) {
    cout << "default argument x " << x << endl;
}

int factorial(int n){
    if (n == 0 || n == 1)
        return n;
    return n * factorial(n-1);
}

int main() {
    int a,b,x,y; 

    a = 1; b = 1;
    x = 10; y = 10;

    cout << "a, b outside function " << a << ", " << b << endl;
    pass_by_value(a,b);
    cout << "a, b outside function " << a << ", " << b << endl;
    
    cout << "x, y outside function " << x << ", " << y << endl;
    pass_by_reference(x, y);
    cout << "x, y outside function " << x << ", " << y << endl;


    default_argument();

    cout << "10 Factorial " << factorial(10) << endl;

    return 0;
}