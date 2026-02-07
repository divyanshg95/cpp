// there is no direct method to conver string to lower case  

#include<iostream>
#include<string>
#include<algorithm>
#include<cctype>

using namespace std;

int main() {

    {
        // to_lower 
        string s1 = "Hello";
        char s2[] = "Hi";

        transform(s1.begin(), s1.end(), s1.begin(), [](unsigned char c) {return tolower(c);});
        transform(s2, s2 + strlen(s2), s2, [](unsigned char c) {return tolower(c);});

        cout << "Hello to "<< s1 << endl;
        cout << "Hi to "<< s2 << endl;
    } 
    {
        // trim 
        string s = "  Hello  ";
        s.erase(s.begin(), find_if(s.begin(), s.end(), [](unsigned char c){return !isspace(c);}));
        s.erase(find_if(s.rbegin(), s.rend(), [](unsigned char c){return !isspace(c);}).base(), s.end());
        cout << "\"  Hello  \" after trimming " << s <<  endl;


    }
    return 0;
}