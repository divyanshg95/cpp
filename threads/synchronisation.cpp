#include<iostream>
#include<semaphore>
#include<thread>
#include<chrono>

using namespace std;

counting_semaphore<2> s(-1);

void worker_task_1() {

    cout << "Task 1 " << this_thread::get_id() << " Progressing" << endl;
    
    this_thread::sleep_for(chrono::microseconds(100)) ;

    cout << "Task 1" << this_thread::get_id() << " Finished" << endl;
    s.release();
}

void worker_task_2() {
    cout << "Task 2 " << this_thread::get_id() << " Progressing" << endl;
    
    this_thread::sleep_for(chrono::milliseconds(30)) ;

    cout << "Task 3" << this_thread::get_id() << " Finished" << endl;
    s.release();
}

void worker_task_3() {
    s.acquire();
    cout << "Task 3 " << this_thread::get_id() << " Progressing" << endl;
    
    this_thread::sleep_for(chrono::milliseconds(30)) ;

    cout << "Task 3" << this_thread::get_id() << " Finished" << endl;
    s.release();
}


int main() {
    thread t1(worker_task_1);
    thread t2(worker_task_2);
    thread t3(worker_task_3);

    if(t1.joinable()) t1.join();
    if(t2.joinable()) t2.join();
    if(t3.joinable()) t3.join();

    return 0;
}

