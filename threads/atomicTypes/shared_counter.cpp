// this excample using atomic type counter to implement that shared counter 

#include<iostream>
#include<atomic>
#include<thread>

using namespace std;

// shared atomic type 
atomic<int> shared_counter{0};

void increment_counter() {
    for (auto i = 0; i < 1000; i++) {
        shared_counter++;
        //shared_counter.fetch_add(1);
    }
}

void decrement_counter() {
    for (auto i = 0; i < 1000; i++) {
        //shared_counter--;
        shared_counter.fetch_sub(1);
    }
}

int main() {
    
    thread t1(increment_counter);
    thread t2(increment_counter);

    t1.join();
    t2.join();

    cout << "Final Value of Counter " << shared_counter << endl;

    thread t3(decrement_counter);
    thread t4(decrement_counter);

    t3.join();
    t4.join();

    cout << "Final Value of Counter " << shared_counter << endl;

    return 0;
}