// This provide an example of producer consumer deque 
// there are many producer thread and consumers thread. each produce and item and go 
// on sleep for random amount of time 

#include<iostream>
#include<mutex>
#include<condition_variable>
#include<chrono>
#include<deque>
#include<thread>

using namespace std;

#define MAX_LENGTH 5

deque<int> d;
condition_variable cv_producer; // signals producer
condition_variable cv_consumer; // signals consumer 
mutex m; // secure mutex   

void producer() {
    for (auto i = 0; i < 10; i++) {
        unique_lock<mutex> ul(m);
        
        cv_producer.wait(ul,[]{ return d.size() <= MAX_LENGTH; });
        int item = i;
        d.push_back(i);

        cout << "Producer " << this_thread::get_id() << " Produced " << ", Item " << item << endl; 
        cv_consumer.notify_one();
    }
}

void consumer() {
    for (int i = 0; i < 10; i++) {
        unique_lock<mutex> ul(m);
        cv_consumer.wait(ul, [] {return !(d.size() == 0); } );

        int item = d.front();
        d.pop_front();

        cout << "Consumer " << this_thread::get_id() << " Consumed " << ", Item " << item << endl; 
        
        cv_producer.notify_one();
    }
    }


int main() {
    thread t1(producer);
    thread t2(producer);

    thread t3(consumer);
    thread t4(consumer);

    t1.join();
    t2.join();
    t3.join();
    t4.join();

    return 0;
}




