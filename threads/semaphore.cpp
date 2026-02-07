#include<iostream>
#include<thread>
#include<semaphore>
#include<chrono>
#include<vector>

using namespace std;

counting_semaphore<3> s(3);

void worker_task() {    
    thread::id thread_id = this_thread::get_id();
    cout << "Thread " << thread_id << "Acquiring Resource "<< endl;
    s.acquire();
    this_thread::sleep_for(chrono::microseconds(20));
    s.release();
    cout << "Thread " << thread_id << "Released Resource "<< endl;
}


int main() {
    vector<thread> threads;
    for (int i = 0; i< 10; i++) {
        threads.push_back(thread(worker_task));
    }

    for (auto& t : threads) {
        if(t.joinable()) t.join();
    }

    return 0;
}