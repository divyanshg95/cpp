//Priority queues are a type of container adaptors, specifically designed such that its first element is always the greatest of the elements it contains, according to some strict weak ordering criterion

// any element can be inserted by only greatest element can be extracted 

// Priority queues are implemented as container adaptors, which are classes that use an encapsulated object of a specific container class as its underlying container, providing a specific set of member functions to access its elements

//The standard container classes vector and deque fulfill these requirements. By default, if no container class is specified for a particular priority_queue class instantiation, the standard container vector is used.


// Also check another files with priority_queue. That also about storing and retriving object in priority queue 

#include<iostream>
#include<queue>

using namespace std;

class mycomparison {
    bool reverse; 
    public:
    mycomparison(bool revParam = false) {
        reverse = revParam;
    }
    bool operator() (int lhs, int rhs) {
        if (reverse) 
            return lhs > rhs;
        else 
            return lhs < rhs; 
    }
};

int main() {
    priority_queue<int> pq;
    typedef priority_queue<int, vector<int>, mycomparison> myq_type;
    
    myq_type forth; // less than comparison 
    myq_type fifth; // greater-than comparison 


    for (int i = 0; i < 10; i++) {
        pq.push(i);
    }
    while (!pq.empty()) {
        cout << pq.top() << ", ";
        pq.pop();
    }

    return 0; 
}





