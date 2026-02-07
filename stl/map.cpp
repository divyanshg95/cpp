//Maps are associative containers that store elements formed by a combination of a key value and a mapped value, following a specific order.

// In a map, the key values are generally used to sort and uniquely identify the elements, while the mapped values store the content associated to this key.

// the types of key and mapped value may differ, and are grouped together in member type value_type, which is a pair type combining both:

// typedef pair<const Key, T> value_type;

// the elements in a map are always sorted by its key following a specific strict weak ordering criterion indicated by its internal comparison object 

//map containers are generally slower than unordered_map containers to access individual elements by their key, but they allow the direct iteration on subsets based on their order.

// Note so if you want use associated map in c++ and you need to to traverse then in that case you should prefer the unordered map 

// The mapped values in a map can be accessed directly by their corresponding key using the bracket operator ((operator[]).

// Maps are typically implemented as binary search trees


#include<iostream>
#include<map>

using namespace std;


bool fncomp (char lhs, char rhs) {return lhs < rhs;}

struct classcomp {
    bool operator() (const char& lhs, const char& rhs) const {return lhs < rhs;}
};

// creation 
// comparison 
// iteration 
// inserting 
// erasing 

int main() {
    map<char, int> first;
    first['a'] = 10;
    first['b'] = 20;
    first['c'] = 30;
    first['d'] = 40;

    
    map<char, int> second = first;
    map<char, int> third(first.begin(), first.end()); 
    
    // struct function operator (notice this is not comparison operator this is other operator)
    map<char, int, classcomp> fourth; 

    bool(*fncp)(char, char) = fncomp;
    map<char, int, bool(*)(char, char)> fifth(fncomp);
    

    // Insertion takes log time, as the backend is implemented using BST.
    // If key is already present in that case key is not inserted 

    pair<char,int> p('x',200);
    first.insert(pair<char, int> ('a',100));
    first.insert(p);


    for (auto it = first.begin(); it != first.end(); it++) {
        cout << it->first << "=>" << it->second << endl;
    }

    // removal based on key takes logrethmic time 
    // removal based on iterator take amortized constant time 

    cout << "Erasing first and x" << endl;
    first.erase(first.begin());
    first.erase('x');

    for (auto it = first.begin(); it != first.end(); it++) {
        cout << it->first << "=>" << it->second << endl; 
    }

    // Use std::map over std::unordered_map when you need to iterate over elements in sorted key order, as it is implemented as a balanced binary tree. Otherwise, std::unordered_map is generally better for performance because it uses a hash table, providing average constant-time () lookups, insertions, and deletions, which is faster than std::map's operations. 


    // find - finds if a key is present in map or not, it present return the iterator, returns map.end is not found 

    if (first.find('b') != first.end()) {
        cout << "b is present in map and erasing that" << endl;
        first.erase('b');
    }


    return 0;

}

