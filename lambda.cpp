#include<iostream>
#include<vector>
#include<algorithm>
#include<iterator>

using namespace std;





int main() {
    vector<int> numbers = {10, 20, 30,40, 60, 90};
    int threshold = 30;

    auto is_greater_than = [threshold] (int n) -> bool {
        return n > threshold;
    };

    int count = count_if(numbers.begin(), numbers.end(), is_greater_than);

    cout << "threshold: " << threshold << endl;
    cout << "Count of numbers > 30: " << count << endl;



    //Assignment A: Simple Arithmetic

    // Task: Write a lambda that takes two integers and returns their sum. Assign this lambda to an auto variable and call it.

    // Focus: Basic syntax, parameter list, and return type deduction.

    auto two_addition = [] (int a, int b) -> int {
        return a + b;
    };

    int num1 = 10;
    int num2 = 20; 

    cout << "Summation of a and b: " << two_addition(num1, num2) << endl;

    
    {
        //Assignment F: Finding an Element (std::find_if)

        // Task: Create a std::vector<int>. Use std::find_if with a lambda to find the first number greater than 50 in the vector. Print the number if found.

        // Focus: Using a lambda as a predicate (a function that returns a boolean).
        cout << "\n\nAssignment F: Finding an Element (std::find_if)" << endl;
        vector<int> filter = {3,9,11, 30, 7};
        int threshold_1 = 50;
        auto find = [threshold_1] (int n)-> bool {
            return n > threshold_1;
        };
        auto it = find_if(filter.begin(),filter.end(), find);
        if (it == filter.end()) {
            cout << "No number greater then " << threshold_1 << endl;
        } else {
            cout << "First number greater than 50 " << *it << endl;
        }
        threshold_1 = 10;
        // the change in the threahold_1 will not be visible in following calls 
        // because the threshold_1 was passed as the value 
        it = find_if(filter.begin(), filter.end(), find);
        if (it == filter.end()) {
            cout << "No number greater then " << threshold_1 << endl;
        } else {
            cout << "First number greater than 50 " << *it << endl;
        }
    }   

    // transform 
    //Assignment G: Transformation (std::transform)

    // Task: Create a std::vector<double>. Use std::transform with a lambda to square every element in the vector, storing the results in a new vector.

    // Focus: Using a lambda to modify data elements.
    {
        vector<int> v1 = {1,2,3,4,5,6};
        vector<int> v2;
        v2.resize(v1.size());
        auto sqr = [](int n) -> int { return n * n; };

        transform(v1.begin(), v1.end(), v2.begin(),  sqr);

        for (auto e : v2)
            cout << e << ", ";

        cout << endl;
        cout << "Hello" << endl;
    }
    return 0;
}