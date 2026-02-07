#include<iostream>
#include<queue>

using namespace std;

// queue <int>
// push(element), pop -> void, front -> element, back -> element, size()

int main(){
    queue<int> first; // empty queue
    
    // inserting elements 
    for (int i = 0; i < 5 ; i++) {
        first.push(i);
    }

    // accessing first element 
    int a = first.front();
    cout << "First element" << a << endl;

    // accessing last element
    int b = first.back();
    cout << "Last element" << b << endl;

    // Direct iteration using a range-based for loop (e.g., for (auto item : myQueue)) is not directly supported for std::queue in C++ because std::queue is a container adaptor that does not expose iterators. It is designed to provide a restricted interface (FIFO) and hides the underlying container.

    // iterating over elements 
    int size = first.size();
    for (int i = 0 ; i < size; i++ ) {
        auto elem = first.front();
        cout << elem << ", ";
        first.pop();
        first.push(elem);
    }
    cout << endl;

    return 0;

}


