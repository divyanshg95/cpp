#include<iostream>
#include<thread>
#include<chrono>


using namespace std;

// Problem : A shared resource is created by one thread, it is passes to other threads and used during there execution. 
// As main thread finished it need to also delete the resouces. However, instead of checking if anyone use that resource in system (like in caching system) use shared_ptr to show object is automatically deleted with all reference goes out of scope use the custom class. 

// Assume that object is only access by all thread in read only mode 


class MyResource {
    int id;
    public:
    MyResource(int i): id(i) {
        cout << "MyObject Created" << endl; 
    }
    ~MyResource() {
        cout << "MyObject Destrcuted" << endl; 
    }

    void process(){
        cout << "Thread " << this_thread::get_id()
            << " processing resource " << id << "...\n";
    }
};


// 
void worker_task(shared_ptr<MyResource> ptr) {
    // shared_ptr copies upon entering the function, 
    // INCREMENTING the use_count 
    
    ptr->process();
    cout << "Thread id " << this_thread::get_id() 
        << " usecount " << ptr.use_count() << endl;

    //use count is automatically decremented as soon as 
    // the method is finished 
}

int main() {
    shared_ptr<MyResource> resource_ptr = make_shared<MyResource>(42);

    cout << "Main thread usecount " << resource_ptr.use_count() << endl;

    thread t1(worker_task, resource_ptr);
    thread t2(worker_task, resource_ptr);

    cout << "Main thread usecount before joining " << resource_ptr.use_count() << endl;

    t1.join();
    t2.join();

    cout << "Main thread usecount before joining " << resource_ptr.use_count() << endl;

    return 0;
}

