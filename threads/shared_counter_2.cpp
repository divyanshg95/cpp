#include<iostream>
#include<thread>
#include<chrono>
#include<mutex>

using namespace std;

// following shared_counter implemented using the unique lock which provide better control over locking and unlocking compared to lock guard 


int shared_counter = 0;
mutex counter_mutex;

void increment_counter() {
    // object is created but lock is not taken 
    unique_lock<mutex> lock(counter_mutex,defer_lock);

    for (int i = 0; i < 10; i++) {
        lock.lock();
        shared_counter++;
        cout << "Counter " << shared_counter << "Thread " << this_thread::get_id() <<endl;
        lock.unlock();
        this_thread::sleep_for(chrono::seconds(1));
    }
}

int main(){
    thread t1(increment_counter);
    thread t2(increment_counter);

    cout << "Main thread started" << endl;

    t1.join();
    t2.join();

    return 0;
}