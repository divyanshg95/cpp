//Stacks are a type of container adaptor, specifically designed to operate in a LIFO context (last-in first-out), where elements are inserted and extracted only from one end of the container.

// The standard container classes vector, deque and list fulfill these requirements. By default, if no container class is specified for a particular stack class instantiation, the standard container deque is used.

// To Understand the stack and queue complexity by defaule you should understand the deque performance 


// example include 
// create stack in which elements are inserted and then extacted 
// iteration will not be possible as this is an container adapter


// stack<int> s
// empty() -> bool, size()-> int, push() -> void, pop -> void, top()-> element
#include<iostream>
#include<stack>

using namespace std;

int main() {
    stack<int> s; 

    for (int i = 0 ; i < 5; i++){
        s.push(i);
    }

    cout << "Number of elements" << s.size() << endl;

    cout << "Top element" << s.top();
    
    while (s.size() > 0) {
        cout << s.top() << ", " << endl;
        s.pop();
    }

    cout << endl;
    return 0;

}