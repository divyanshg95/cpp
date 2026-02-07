#include<iostream>
#include<thread>
#include<chrono>

using namespace std;

void background_task() {
    cout << "[Detached Thread]: Starting Background Task" << endl;
    this_thread::sleep_for(chrono::seconds(2));
    cout << "[Detached Thread]: Work Finished" << endl;
}

void computation(int delay_ms) {
    cout << "[Joined Thread]: Starting computation with delay" << endl;
    this_thread::sleep_for(chrono::milliseconds(delay_ms));
    cout << "[Joined Thread]: Work Finished" << endl;
}

int main() {
    cout << "-- Main Thread Started --" << endl;

    thread t1(background_task);
    cout << "Main thread detaching t1 (ID " << t1.get_id() << ")" << endl;
    t1.detach();

    // Thread 2 Join example 
    thread t2(computation, 500);
    cout << "Main thread starting t2 (ID " << t2.get_id() << ")" << endl;

    if(t2.joinable()){
        cout << "Main thread waiting for t2 to join" << endl;
        t2.join();
        cout << "Main thread confirmed t2 has joined" <<endl;
    }


    // let's wait for some more time for main thread 
    this_thread::sleep_for(std::chrono::milliseconds(500));

    cout << "-- Main thread finished-- " << endl;

    return 0;
}