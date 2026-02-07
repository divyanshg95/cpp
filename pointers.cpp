#include<iostream>

using namespace std;

// pointer is a variable that those the address of other variable

int main() {
    int a = 10;

    // address of operator 
    int * addr = &a;

    // dereference operator 
    int b = *addr;


    cout << "Address of a " << addr << endl;
    cout << "Value of b " << b << endl;


    // Declaring pointer - all have same size, but point to different datatypes 
    int * integerPointer;
    char * characterPointer; 
    float * floatPointer; 


    // pointer and arrays 
    int arr[5];
    int *arrp; 
    arrp = arr; * arrp = 10;
    arrp++; 
    *arrp = 20;

    *(arr+2) = 30;
    arr[3] = 40;
    arrp = &arr[4]; *arrp = 50;

    for (int n = 0; n < sizeof(arr)/sizeof(int); n++) {
        cout << arr[n] << ", ";
    }
    cout << endl;

    // pointer initialisation - pointer can be intialised with address or by another pointer 
    


    return 0;
}
