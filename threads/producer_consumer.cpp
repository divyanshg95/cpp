#include<iostream>
#include<thread>
#include<mutex>
#include<condition_variable>
#include<chrono>
#include<random>

using namespace std; 


#define MAX_BUFFER_SIZE 5
vector<int> buffer;
mutex buffer_lock;
condition_variable cv_consumer; 
condition_variable cv_producer;


random_device rd;
mt19937 gen(rd());
uniform_int_distribution<> distrib(100,500);


bool check_predicate( ) {
    return buffer.size() < MAX_BUFFER_SIZE;
}

void producer() {
    for (int i =0 ; i < 10 ; i++) {
        this_thread::sleep_for(chrono::milliseconds(distrib(gen)));

        unique_lock<mutex> lock(buffer_lock);

        cv_producer.wait(lock, check_predicate);

        int item = i;
        buffer.push_back(item);
        std::cout << "[Producer] -> Produced: " << item 
                  << " | Buffer Size: " << buffer.size() 
                  << std::endl;
        
        lock.unlock();
        cv_consumer.notify_one();
    }
    
}


bool buffer_empty(){
    return !buffer.empty();
}

void consumer(){
    for(int i =0; i < 10; i++) {
        
        unique_lock<mutex> lock(buffer_lock);

        cv_consumer.wait(lock, buffer_empty);
        
        int item = buffer.front();
        buffer.erase(buffer.begin());

        std::cout << "[Consumer"<< "] <- Consumed: " << item 
                  << " | Buffer Size: " << buffer.size() 
                  << std::endl;
        lock.unlock();
        cv_producer.notify_one();
        
        this_thread::sleep_for(chrono::milliseconds(distrib(gen)));

    }
}

int main() {
    thread con(consumer);
    thread prod(producer);

    con.join();
    prod.join();

    return 0;
}