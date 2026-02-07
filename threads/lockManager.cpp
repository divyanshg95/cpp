#include<iostream>
#include<condition_variable>
#include<mutex>
#include<unordered_map>
#include<queue>
#include<thread>

using namespace std;

// has lock_table -> resource_id 
//      - an queue of associated request  
// acquire -> 
//      - check if resource is available grant the request 
//      - if resource is not available add the transaction in waiting queue 
// release (resource_id, transaction_id) ->
//      - release the resource 
//      - remove the transaction request from the top of the queue 
//      - assign the request to another transaction 

// this will have one problem, what you will wake up all the thread which are waiting for the resource 
// you can avoid the thundering Herd issue by simply 

enum class LockType {
    SHARED,
    EXCLUSIVE
};


struct LockRequest {
    int transaction_id; 
    LockType type; 
    bool granted;
    LockRequest(int id, LockType type, bool granted) {
        id = id;
        type = type;
        granted = granted;
    }
};

struct ResourceControlBlock {
    mutex mtx; // control concurrent access to this RCB
    condition_variable cv; // all waiting thread will be waiting 
    queue<LockRequest> wait_queue;
    bool locked = false; 
};  



mutex global_mtx; // protect the lock_table
mutex cout_mtx;   // protect cout from interleaved output
// lock_table - resource_id -> resource_control_block
unordered_map<int, ResourceControlBlock*> lock_table;

void thread_safe_print(const string& message) {
    lock_guard<mutex> lg(cout_mtx);
    cout << message << endl;
}


bool acquire(int resource_id, int transaction_id, LockType type) {
    
    ResourceControlBlock * rcb;
    {
        lock_guard<mutex> lg(global_mtx);
        if (lock_table.find(resource_id) == lock_table.end()) {
            lock_table[resource_id] = new ResourceControlBlock();
        }
        rcb = lock_table[resource_id];
    }
    
    unique_lock lock(rcb->mtx);
    LockRequest rq(transaction_id, type, false); 
    thread_safe_print("Transaction " + to_string(transaction_id) + " requesting lock on resource " + to_string(resource_id));
    rcb->wait_queue.push(rq);

    rcb->cv.wait(lock, [rcb, transaction_id](){ return !rcb->locked || rcb->wait_queue.front().transaction_id == transaction_id;});
    rcb->locked = true;
    rcb->wait_queue.front().granted = true;
    thread_safe_print("Transaction " + to_string(transaction_id) + " acquired lock on resource " + to_string(resource_id));
    return true;
}

bool release(int resource_id, int transaction_id){
    ResourceControlBlock * rcb = nullptr;
    {
        lock_guard<mutex> lc(global_mtx);
        rcb = lock_table[resource_id];
    }
    
    lock_guard<mutex> lg(rcb->mtx);
    thread_safe_print("Transaction " + to_string(transaction_id) + " releasing lock on resource " + to_string(resource_id));
    rcb->wait_queue.pop();
    rcb->locked = false;
    rcb->cv.notify_all();
    return true;
}

int main() {
    
    
    auto worker = [](int resource_id, int transaction_id, const string& name) {
        //thread_safe_print(name + " (txn " + to_string(transaction_id) + ") attempting to acquire lock");
        acquire(resource_id, transaction_id, LockType::EXCLUSIVE);
        //thread_safe_print(name + " (txn " + to_string(transaction_id) + ") acquired lock");
        
        this_thread::sleep_for(chrono::milliseconds(500));
        
        //thread_safe_print(name + " (txn " + to_string(transaction_id) + ") releasing lock");
        release(resource_id, transaction_id);
    };
    
    thread t1(worker,1 ,1, "Thread1");
    thread t2(worker,1,  2, "Thread2");
    thread t3(worker,2,  4, "Thread3");
    thread t4(worker,2, 3, "Thread4");
    
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    
    return 0;
}