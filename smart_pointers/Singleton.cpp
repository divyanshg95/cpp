#include<iostream>

using namespace std; 

class MySingleton {
    public:
    MySingleton(const MySingleton &) = delete;
    void operator=(const MySingleton &) = delete;

    static MySingleton & getInstance() {
        static MySingleton instance; 
        return instance; 
    }

    private: 
        MySingleton() {
            cout << "Default constructor is called" << endl;
        }

};

int main() {
    MySingleton & ms1 = MySingleton::getInstance();
    MySingleton & ms2 = MySingleton::getInstance();

    //cout << ms1 << endl;
    //cout << ms2 << endl;

    return 0;
}