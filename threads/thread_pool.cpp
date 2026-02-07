#include<iostream>
#include<mutex>
#include<condition_variable>
#include<queue>
#include<vector>
#include<thread>
#include<chrono>

using namespace std;
class Job {
	    static int counter ; 
        int id;
	public:
        Job(); 
	    int getId();
	    void execute();
};

int Job::counter = 0;
Job::Job():id(counter++){};
int Job::getId() {return id;}
void Job::execute() { this_thread::sleep_for(chrono::milliseconds(5000)); }


class ThreadPool {
	vector<thread> threads;
	int numThreads;
	mutex m;
	condition_variable cv;
	queue<Job> jobs;
	bool isShutdown; 

	public:
	ThreadPool(int numThreads);
	void execute();
	void submit(Job job);
	void shutdown();
	~ThreadPool();
};

ThreadPool::ThreadPool(int numThreads) : numThreads(numThreads), isShutdown(false) {
	for(int i = 0; i < numThreads; i++) {

		threads.push_back(thread(&ThreadPool::execute, this));
	}
}

// each thread will check for a task in queue, if queue is empty the thread will be blocked
void ThreadPool::execute() {
	while (!isShutdown) {
		unique_lock<mutex> ul(m);
		cv.wait(ul, [this] { return !jobs.empty()  or isShutdown; } );
		if(isShutdown && jobs.empty())
			return;
		Job j = jobs.front();
		jobs.pop();
		ul.unlock();
		j.execute();
	}
}

void ThreadPool::submit(Job j) {
    cout << "New Job Submiited" << endl;
	unique_lock<mutex> ul(m);
	jobs.push(j);
	cv.notify_one();
}

void ThreadPool::shutdown() {
    cout << "Shutting down the thread pool" << endl;
	isShutdown = true;
	cv.notify_all();
}

ThreadPool:: ~ThreadPool() {
	isShutdown = true;
	cv.notify_all();
	for(auto & t : threads) 
		t.join();
}


int main() {
    ThreadPool tp(3);
    tp.submit(Job());
    tp.submit(Job());
    tp.submit(Job());
    tp.submit(Job());
    tp.submit(Job());

    this_thread::sleep_for(chrono::microseconds(90));
    tp.shutdown();

    return 0;
}