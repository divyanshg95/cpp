// Vectors are sequence containers representing arrays that can change in size.
// vectors use contiguous storage locations for their elements
// But unlike arrays, their size can change dynamically, with their storage being handled automatically by the container.




// Compared to the other dynamic sequence containers (deques, lists and forward_lists), vectors are very efficient accessing its elements (just like arrays) and relatively efficient adding or removing elements from its end. For operations that involve inserting or removing elements at positions other than the end, they perform worse than the others, and have less consistent iterators and references than lists and forward_lists.


// dyanmic array 
// insertion, deletion at end is fast 
// direct access 


#include<iostream>
#include<vector>
using namespace std;






// push_back
// pop_back 
// insert
// erase 
// clear 

// begin
// end

// size
// empty()

// []
// at 
// front - return value reference 
// last - return value reference 
// 


void print(vector<int> & v, string name) {
    cout << name << ": ";
    for (auto it = v.begin(); it != v.end(); it ++) {
        cout << *it << ", ";
    }
    cout << endl;

    cout << name << ": ";
    for (int i = 0; i < v.size(); i++) {
        cout <<  v[i] << ", ";
    }
    cout << endl;
}

int main() {
    vector<int> first; 
    vector<int> second(4,100);      // four ints with value 100
    vector<int> third(second.begin(), second.end()); 
    vector<int> fourth(third);

    fourth = third; // assign all element from thrid to fourth 

    
    cout << "second" << endl;
    print(second,"second");

    // insertion 
    second.push_back(11);
    second.push_back(12);
    
    // access 
    cout << second[0] << endl;
    cout << "front " << second.front() << endl;
    cout << "back " << second.back() << endl;
    

    //removal 
    second.pop_back(); 
    // erase only takes iterator 
    //second.erase(10);
    
    return 0;

}



