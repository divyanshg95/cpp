#include<iostream>
#include<thread>
#include<mutex>
#include<chrono>

using namespace std;

// Following implementation directly relies on the mutex and does not use lock_guard


int shared_counter = 0;
mutex counter_mutex;

void increment_counter() {
    try {
        for (int i = 0; i < 100; i++) {
            // Manual lock/unlock per your request. Ensure unlock on exceptions.
            counter_mutex.lock();
            try {
                shared_counter++;
                cout << "Counter " << shared_counter << " Thread: " << this_thread::get_id() << endl;
            } catch (const exception &ex) {
                // release the mutex before handling
                counter_mutex.unlock();
                cerr << "Exception while updating counter in thread " << this_thread::get_id()
                     << ": " << ex.what() << endl;
                // stop this thread's activity
                return;
            } catch (...) {
                counter_mutex.unlock();
                cerr << "Unknown exception while updating counter in thread " << this_thread::get_id() << endl;
                return;
            }

            // normal unlock
            counter_mutex.unlock();

            this_thread::sleep_for(chrono::seconds(1));
        }
    } catch (const exception &ex) {
        cerr << "Exception in thread " << this_thread::get_id() << ": " << ex.what() << endl;
    } catch (...) {
        cerr << "Unknown exception in thread " << this_thread::get_id() << endl;
    }
}

int main() {
    try {
        thread t1(increment_counter);
        thread t2(increment_counter);

        cout << "Main Thread: started worker threads" << endl;

        // Join threads and handle potential exceptions from join
        try {
            if (t1.joinable()) t1.join();
        } catch (const exception &ex) {
            cerr << "Exception while joining t1: " << ex.what() << endl;
        }

        try {
            if (t2.joinable()) t2.join();
        } catch (const exception &ex) {
            cerr << "Exception while joining t2: " << ex.what() << endl;
        }

    } catch (const system_error &se) {
        cerr << "Failed to create threads: " << se.what() << " (code " << se.code() << ")" << endl;
        return 1;
    } catch (const exception &ex) {
        cerr << "Unexpected exception in main: " << ex.what() << endl;
        return 1;
    } catch (...) {
        cerr << "Unknown fatal exception in main" << endl;
        return 1;
    }

    cout << "Main Thread: workers finished, final counter = " << shared_counter << endl;
    return 0;
}