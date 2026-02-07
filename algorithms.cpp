// following file checks various algoritms applied on c++




#include<iostream>
#include<algorithm>
#include<vector>

using namespace std;

int main() {

    vector<int> v = {10,21,45,6,0,30};

    // all_of - test condition on all elements in range 
    // Returns true if pred returns true for all the elements in the range [first,last) or if the range is empty, and false otherwise
    if(all_of(v.begin(), v.end(), [](int n)->bool { return n%2 == 0; }))
        cout << "All elements are even" << endl;
    else 
        cout << "All elements are not even" << endl;

    if(all_of(v.begin(), v.end(), [](int n)->bool { return n >= 0; }))
        cout << "All elements are positive" << endl;
    else 
        cout << "All elements are not positive" << endl;

    // Returns true if pred returns true for any of the elements in the range [first,last), and false otherwise.
    // If [first,last) is an empty range, the function returns false.

    if (!any_of(v.begin(), v.end(), [](int n) { return n > 100;}))
        cout << "All numbers are smaller than 100" << endl;


    // for_each
    // Applies function fn to each of the elements in the range [first,last).
    // Unary function that accepts an element in the range as argument.
    // This can either be a function pointer or a move constructible function object.
    // Its return value, if any, is ignored.
    

    // find 
    // Returns an iterator to the first element in the range
    // if not found return last 
    int a[] = {10,20,30,40,50,60};
    int * p = find (a, a+5, 40);
    if (p != a+4) 
        cout << "Element found in array " << * a << endl;
    else 
        cout << "Element not found in array" << endl;

    vector<int>::iterator it = find(v.begin(), v.end(), 0);
    if (it != v.end()) 
        cout << "Element found in array " << *it << endl;


    // find_if 
    // Returns an iterator to the first element in the range [first,last) for which pred returns true. If no such element is found, the function returns last.
    auto find_elem = find_if(v.begin(), v.end(), [](int n) {return n%2 !=0 ;});
    if (find_elem != v.end()) 
        cout << "First odd element is " << *find_elem << endl;


    // count 
    // Returns the number of elements in the range [first,last) that compare equal to val.
    // The function uses operator== to compare the individual elements to val.
    int nums[] = {10,20,30,50,20,20};
    int c = count(nums, nums + 6, 20);
    cout << "Number of occurances of 20 " << c << endl;

    vector<int> v1(nums, nums + 6);
    c = count(v1.begin(), v1.end(), 10);
    cout << "Number of occurances of 10 " << c << endl; 

    // count_if 
    // Returns the number of elements in the range [first,last) for which pred is true.
    c = count_if(nums, nums+6, [](int n) { return n % 2 == 0;});
    cout << "Number of even elements " << c << endl;

    // reverse - in place reversal 
    // reverse the elements in the range 
    reverse(v.begin(), v.end());

    cout << "Reversed Vector :"; 
    for_each(v.begin(), v.end(), [] (int n) {cout << n << ", "; });
    cout << endl;


    // sort - inplace sorting 
    // The elements are compared using operator< for the first version, and comp for the second.
    int nums2[] = {10, 3, 2, 1, 40, 30};
    sort(nums2, nums2+6);
    
    for (int i = 0; i < 6; i++) 
        cout << nums2[i] << ", ";
    cout << endl;


    sort(v.begin(), v.end());
    cout << "Sorted Vector : "; 
    for_each(v.begin(), v.end(), [] (int n) {cout << n << ", "; });
    cout << endl;

    // min  
    cout << "min(3,2)= " << min(3,2) << endl;
    cout << "min('z','a')= " << min('z','a') << endl;

    // max
    cout << "max(3,2)= " << max(3,2) << endl;
    cout << "max('z','a')= " << max('z','a') << endl;

    // min_element
    cout << "smallest element " << *min_element(v.begin(), v.end()) << endl;

    // max_element
    cout << "largest element " << *max_element(v.begin(), v.end()) << endl;






    return 0;
}