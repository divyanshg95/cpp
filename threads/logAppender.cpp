#include<iostream>
#include<mutex>
#include<thread>
#include<vector>
#include<condition_variable>
#include<chrono>

using namespace std; 

struct LogEntry {
    int processingID;
    string message;
};


// Singleton class 
class LogAppender {
    int last_processed_id;
    static int next_id;  // thread 

    vector<LogEntry> buffer;
    mutex lock_buffer;   // mutex to protect buffer 
    mutex lock_notify_client; // mutex to notify client; 
    

    condition_variable cv_wakeup_worker;     // notify the worker 
    condition_variable cv_notify_client;    // notify client

    thread wt;
    
    bool shutdown;
    const int MAX_BUFFER_SIZE = 100;
    const chrono::seconds MAX_WAIT_TIME{30}; // MAX_LATENCY_TIME 

    public:
    LogAppender():last_processed_id(0),shutdown(false) {
        wt = thread(&LogAppender::worker, this);
    }
    ~LogAppender() {
        shutdown = true; 
        cv_wakeup_worker.notify_one();
        if (wt.joinable()) wt.join(); 
    }
    bool append(LogEntry logEntry) {
        int c_id = 0;
        {
            lock_guard<mutex> lock(lock_buffer);
            c_id = next_id++;
            logEntry.processingID = c_id;
            buffer.push_back(move(logEntry));
            
            cout << "Added " << c_id << endl;
            cv_wakeup_worker.notify_one();
        }

        {
            unique_lock<mutex> c_lock(lock_notify_client);
            cv_notify_client.wait(c_lock, [this,c_id](){return this->last_processed_id >= c_id;});
            cout << "Notified " << c_id << endl;
            return true; 
        }
    }


    void worker() {
        vector<LogEntry> batch;
        while(true) {

            {
                unique_lock<mutex> lock(lock_buffer);
                cv_wakeup_worker.wait_for(lock, MAX_WAIT_TIME,  [this](){return (buffer.size() >= MAX_BUFFER_SIZE || shutdown || !buffer.empty());});

                if(shutdown && buffer.empty())
                    break; 
                if (buffer.empty())
                    continue;

                batch.swap(buffer);
                
            }

            // Critical Section 
            // fflush 
            // fsync()
            cout << "Wring Batch to Disk" << endl;
            {
                lock_guard<mutex> lock(lock_notify_client);
                last_processed_id = batch.back().processingID;
                batch.clear();
                cout << "Last Processed ID " << last_processed_id << endl;
                cv_notify_client.notify_all();
            }
        }
    }
};

int LogAppender::next_id = 1;



int main() {
    LogAppender appender;

    auto client = [&appender](int client_id) {
        for (int i = 0; i < 100; ++i) {
            LogEntry entry{client_id * 1000 + i, "Log from client " + to_string(client_id)};
            appender.append(entry);
            this_thread::sleep_for(chrono::seconds(5));
        }
    };

    vector<thread> clients;
    for (int i = 0; i < 3; ++i) {
        clients.emplace_back(client, i);
    }

    for (auto& t : clients) {
        t.join();
    }

    return 0;
}



