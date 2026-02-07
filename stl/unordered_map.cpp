// unordered_maps are based on hash table that's why provide constant time access and retrival and storage 

// unqiue keys are stored 

// elements are not stored in any particular sorted order, keys are organised inside the buckets 

// creation
// insertion - operator and method - insert 
// existance 
// traversion  


#include<iostream>
#include<unordered_map>


using namespace std;



// always pass the stl object by reference to avoid the unnecessary copy 
void print(unordered_map<char, int> & arg) {
    for(auto it = arg.begin(); it != arg.end(); it++) {
        cout << it->first << "=>" << it->second << endl;
    }
}

int main() {
    unordered_map<char, int> first; 

    first.insert(pair<char, int>('a', 10));
    first.insert(pair<char, int>('b', 20));
    first.insert(pair<char, int>('c', 30));
    first['d'] = 40;

    unordered_map<char, int> second(first);
    unordered_map<char, int> third(first.begin(), first.end());

    print(first);


    if (first.find('a') != first.end()) {
        auto it = first.find('a');
        cout << "10 is present in map" << it->first << "=>" << it->second << endl;
    } 


    if (first.find('z') == first.end()) {
        cout << "z not present in map" << endl;
    }

    first.erase('a');

    cout << "erased a from the map" << endl;

    print(first);
    
    return 0;


}

