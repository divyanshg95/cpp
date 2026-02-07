#include<sstream>
#include<iostream>
#include<string>

using namespace std;

int main() {
    // Number to string 
    int num = 10; 
    stringstream ss;
    ss << num;
    string text = ss.str();
    cout << text << endl;
    ss.clear();

    // string to number 

    string ten ("10");
    ss >> num;
    cout << num << endl;
    ss.clear();

    string sentence = "C++ is powerful language";
    ss << sentence;
    string word;
    while (ss >> word) {
        cout << word << endl;
    }

}