// unordered set is implemented using hash table at backend 
// it provides very fast speed for insertion, deletion and searching element 

// on the other hand set is implemented using balanced binary tree mostly read black tree 
// which take O(n) time 


#include<iostream>
#include<unordered_set> 

using namespace std;

void print(unordered_set<int>& s) {
    for(auto it = s.begin(); it != s.end(); it++) {
        cout << *it << ", ";
    }
    cout << endl;
}


int main() {
    unordered_set<int> s;
    s.insert(1);
    s.insert(10);
    s.insert(20);

    unordered_set<int> second(s);

    print(s);

    if(s.find(1)!= s.end()) {
        cout << "1 exists in set" << endl;
    }

    s.erase(1);
    cout << "Erased 1" << endl;
    print(s);

    return 0; 

}

