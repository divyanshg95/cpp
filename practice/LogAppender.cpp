#include<iostream>
#include<mutex>
#include<condition_variable>
#include<thread>
#include<vector>
#include<deque>

using namespace std;

struct LogEntry {
    int id;
    string message;
};

class LogAppender {
    private: 

    deque<LogEntry> buffer; 
    mutex lock_buffer;
    condition_variable cv_wakeup_worker;
    condition_variable cv_notify_client;
    int last_processed_id = 0;

    static int next_id;

    public:
    void append(LogEntry logEntry) {
        int c_id; 

        {
            lock_guard<mutex> lg(lock_buffer);
            c_id = next_id++;



        }
    }

}