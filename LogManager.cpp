#include<iostream>
#include<mutex>
#include<map>
#include<string>
#include<thread>

using namespace std;

class Logger {
    private:
    string name;

    public:
    Logger(string name) : name(name) {}

    enum class LogLevel {
        INFO,
        WARNING,
        ERROR
    };

    void log(const string& message, LogLevel level) {
        lock_guard<mutex> lg(log_mtx);
        cout << "[" << to_string(static_cast<int>(level)) << "] " << message << endl;
    }

    private:
    mutex log_mtx;
};


class LogManager {
    private:
    static map<string, shared_ptr<Logger>> & getRegistry(){
        // Static will be initialized only once, so map remains consistent across calls
        static map<string, shared_ptr<Logger>> loggers;
        return loggers;
    }

    public:
    static shared_ptr<Logger> getLogger(const string& name){
        auto& reg = getRegistry();
        if (reg.find(name) == reg.end()){
            reg[name] = make_shared<Logger>(name);
        }
        return reg[name];
    }

};

int main() {
    auto optimiser = LogManager::getLogger("Optimiser");
    auto executor = LogManager::getLogger("Executor");

    optimiser->log("Starting optimisation phase", Logger::LogLevel::INFO);
    executor->log("Starting execution phase", Logger::LogLevel::INFO);

    #include<thread>

    auto log_from_optimiser = [&optimiser]() {
        for (int i = 0; i < 300; ++i) {
            optimiser->log("Optimisation step " + to_string(i), Logger::LogLevel::INFO);
            this_thread::sleep_for(chrono::milliseconds(1000 + rand() % 1000));
        }
    };

    auto log_from_executor = [&executor]() {
        for (int i = 0; i < 300; ++i) {
            executor->log("Execution step " + to_string(i), Logger::LogLevel::INFO);
            this_thread::sleep_for(chrono::milliseconds(1000 + rand() % 1000));
        }
    };

    thread t1(log_from_optimiser);
    thread t2(log_from_executor);

    t1.join();
    t2.join();

    return 0;
}