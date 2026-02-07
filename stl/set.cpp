// sets are containers that store unique elements following a specific order.

//In a set, the value of an element also identifies it (the value is itself the key, of type T), and each value must be unique. The value of the elements in a set cannot be modified once in the container (the elements are always const), but they can be inserted or removed from the container.

// Internally, the elements in a set are always sorted following a specific strict weak ordering criterion indicated by its internal comparison object (of type Compare). - For objects you have to define this method 



//Sets are typically implemented as balanced binary search trees (red black tree)   .So generally the complexity is around O(logN)

//set containers are generally slower than unordered_set containers to access individual elements by their key, but they allow the direct iteration on subsets based on their order.

#include<iostream>
#include<set>

using namespace std;

bool fncomp(int lhs, int rhs) {
    return lhs > rhs;
}


void print(set<int> &s, string name) {
    cout << name << ": ";
    for (auto it = s.begin(); it != s.end(); it++) {
        cout << *it << ", ";
    }
    cout << endl;
}

int main() {
    set<int> first; 
    set<int> second = {0,1,2,3,4};
    set<int> third(second);     // copy of second

    print(second, "second");

    // function pointer
    bool (*fn_pt) (int, int ) = fncomp; 
    set<int, bool (*) (int, int)> sixth(fn_pt); // function pointer as compure 

    sixth.insert(second.begin(), second.end());
    
    cout << "sixth" << ": ";
    for (auto it = sixth.begin(); it != sixth.end(); it++) {
        cout << *it << ", ";
    }

    cout << endl;

    if(sixth.find(1) != sixth.end()) {
        cout << "1 is present in set" << endl;
    }

    sixth.erase(1);

    cout << "erased 1" << ": ";
    cout << "sixth" << ": ";
    for (auto it = sixth.begin(); it != sixth.end(); it++) {
        cout << *it << ", ";
    }

    cout << endl;

    return 0; 


}
