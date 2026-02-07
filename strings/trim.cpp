#include<iostream>
#include<string>
#include<algorithm>
#include<cctype>

using namespace std;

void ltrim(string & s) {
    s.erase(s.begin(), find_if(s.begin(), s.end(), [](char & ch) {return !isspace(ch);}));
}

void rtrim(string & s) {
    s.erase(find_if(s.rbegin(), s.rend(), [](char & ch) {return !isspace(ch);}).base(), s.end());

    
    
}



int main() {
    string s = "  \n\t Hello World \t ";
    cout << s << " size : " << s.length() << endl;
    ltrim(s);
    
    cout << s << " size : "<< s.length() <<  endl;
    rtrim(s);
    cout << s << "size : "<< s.length() <<endl;
    return 0; 
}