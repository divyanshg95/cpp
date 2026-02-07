#include<iostream>
#include<vector>
#include<climits>


using namespace std;

int rodCut(int n, vector<int>& price) {
    if(n == 0)
        return 0; 

    int maxPrice = INT_MIN;
    for (int i = 1; i < n; i++) {
        maxPrice = max(maxPrice, price[i-1] + rodCut(n-i, price));
    }
    return maxPrice;
}