#include<iostream>
#include<mutex>
#include<thread>

using namespace std; 

mutex m;
int shared_counter = 0;
unique_lock<mutex> ul(m, defer_lock);

void increment_counter() {
    for (auto i = 0; i < 1000; i++) {
        ul.lock();
        shared_counter++;
        ul.unlock();
    }
}

int main() {
    thread t1(increment_counter);
    thread t2(increment_counter);

    t1.join();
    t2.join();

    cout << "Final value of counter " << shared_counter << endl;

    return 0;
}



