// spliting word on single delimiter 
#include<iostream>
#include<sstream>
#include<string>
#include<vector>

using namespace std; 

vector<string> splitString(string & sentence, char delimeter) {
    stringstream ss(sentence); 
    string token;
    vector<string> words; 
    while(getline(ss, token, delimeter )) {
        words.push_back(token);
    }
    return words;
}


int main() {
    string data = "Apple:Banana:Cherry:Date";
    char delim = ':';
    vector<string> result = splitString(data, delim);
    for_each(result.begin(), result.end(), [](string s) { cout << s << endl;});

    return 0;
}

