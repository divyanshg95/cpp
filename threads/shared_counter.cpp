#include<iostream>
#include<mutex>
#include<thread>
#include<chrono>

using namespace std;

int shared_counter = 0;

mutex counter_mutex; 

void increment_counter(){
    for (int i = 0; i < 100; i++) {
        lock_guard<mutex> lock(counter_mutex);
        shared_counter++;
        cout << "Counter : " << shared_counter << " Thread: " << this_thread::get_id() << endl;
        this_thread::sleep_for(chrono::seconds(1));
    }
}

int main() {
    thread t1(increment_counter);
    thread t2(increment_counter);

    cout << "Main Thread: Both Thread Started" << endl;

    t1.join();
    t2.join();

    cout << "Final Value of Shared Counter" << shared_counter << endl;

    return 0;

}