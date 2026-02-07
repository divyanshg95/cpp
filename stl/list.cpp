
// create a list 
// initialise with set of objects 
// add(front back)/remove objects 
// treaverse 


#include<iostream>
#include<list>

using namespace std;




int main() {
    list<int> l1;
    list<int> l2(4,10);
    list<int> l3(l2.begin(), l2.end());
    list<int> l4(l3);
    
    int a[] = {10,20,30,40};
    list<int> l5(a, a + sizeof(a)/sizeof(int));

    for(list<int>::iterator it = l5.begin(); it != l5.end(); it++ ) {
        cout << *it << ", ";
    }
    cout << endl;


    cout << "front " << l5.front() << endl;
    cout << "back " << l5.back() << endl;

    l5.push_back(60);
    l5.push_front(1);

    for (auto it = l5.begin(); it != l5.end(); it++) 
        cout << *it << ", ";
    cout << endl;

    l5.splice(l5.end(), l5, l5.begin());

    for (auto it = l5.begin(); it != l5.end(); it++) 
        cout << *it << ", ";
    cout << endl;

    l5.erase(l5.begin());

    for (auto it = l5.begin(); it != l5.end(); it++) 
        cout << *it << ", ";
    cout << endl;

    return 0;
}





