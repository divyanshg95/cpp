#include<iostream>
#include<mutex>
#include<thread>

using namespace std;

mutex m;
int counter = 0; 

void increment_counter() {
    for (auto i = 0; i < 1000; i++) {
        m.lock();
        counter++;
        m.unlock();
    }
}

int main() {
    thread t1(increment_counter);
    thread t2(increment_counter);

    t1.join();
    t2.join();

    cout << "Final counter value " << counter << endl;
    return 0;
}
