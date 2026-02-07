#include<iostream>

using namespace std;



// TODO 
// Try out malloc, alloc, free 

int main() {
    // dynamically allocate memory using the new 
    int * a;
    int * arr; 
    int size;

    a = new int;
    *a = 10;
    delete a; 



    cout << "Enter the size of array" << endl;
    cin >> size;
    arr = new int[size];

    cout << "Assigning values to array" << endl;
    for (int i = 0; i < size; i++) {
        arr[i] = i *2;
    }
    cout << "Printing array" << endl;
    for (int i = 0; i < size; i++) {
        cout << arr[i] << ", ";
    }
    cout << endl;

    cout << "Free memory" << endl;

    delete [] arr;

    return 0; 
} 


