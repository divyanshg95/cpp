#include<iostream>
#include<vector>
#include<latch>
#include<chrono>
#include<thread>

using namespace std;

latch start_latch(3);

void worker_thread() {
    cout << "Thread Started " <<  this_thread::get_id() << endl;
    this_thread::sleep_for(chrono::microseconds(60));
    start_latch.count_down();
    cout << "Thread Finished " << this_thread::get_id() << endl;
}

int main() {
    vector<thread> threads;

    for (int i = 0; i < 3; i++) {
        threads.push_back(thread(worker_thread));
    }

    cout << "Main Thread waiting" << endl;
    start_latch.wait();
    cout << "All participants are finished" << endl;

    for(auto & thread: threads )
        thread.join();

    return 0;
}