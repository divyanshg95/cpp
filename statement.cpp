#include<iostream>
using namespace std;

int main() {
    int x = 10;
    if (x == 10)
        cout << "x is 10" << endl;
    else if (x == 5)
        cout << "x is 5" << endl;
    else
        cout << x << " is not 10" << endl;
    

    // while loop
    int n = 10;
    while (n > 0) {
        cout << n << " ";
        n--;
    }
    cout << endl;

    string str; 
    do {
        cout << "enter string " << endl; 
        cin >> str;
        cout << "you entered " << str << endl;
    } while (str != "goodbye");


    for (int i = 10; i > 0 ; i--) {
        cout << i << ", "; 
    }
    cout << endl;

    string s1 = "Hello";
    for (char c : s1) {
        cout << "[" << c << "]";
    }
    cout << endl;

    for (auto c : s1) {
        cout << "[" << c << "]";
    }
    
    cout << endl;


    for (int i = 0; i < 10 ; i++) {
        if (i %2 == 0)
            continue;
        cout << i << " ";
        if (i == 9)
            break;
    }


    int x = 10;
    switch (x) {
    case 1:
        cout << "1" << endl; 
        break;
    case 2:
        cout << "2" << endl;
        break;
default:
        cout << "default" << endl;
    }

    return 0; 
       
}