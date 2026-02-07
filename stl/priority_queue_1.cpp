// Priority queue storing the objects.  

#include<iostream>
#include<queue>

using namespace std;

struct Job {
    int priority;
    string desc;

    bool operator < ( const Job & other) const{
        return priority < other.priority;
    }
};

int main() {
    priority_queue<Job> pq;

    pq.push({3, "Hello" });
    pq.push({1, "Hi" });
    pq.push({2, "Bye" });

    pq.emplace(4, "Feature");

    while (!pq.empty()) {
        Job job = pq.top();
        cout << "Job (" << job.priority << job.desc << ") " << endl;
        pq.pop();
    }

    return 0;

}
