//because strings are, in fact, sequences of characters, we can represent them also as plain arrays of elements of a character type.

// Null-terminated char sequence have the last element with is null and it is counted in size 
// but when you check the string.size() - it return the length without including termination char   
 // char myword[] = { 'H', 'e', 'l', 'l', 'o', '\0' };

// The above declares an array of 6 elements of type char initialized with the characters that form the word "Hello" plus a null character '\0' at the end.


// Initialising with sequence of chars
// char myword[] = { 'H', 'e', 'l', 'l', 'o', '\0' };
// Initialising with string litrals - which is internally converted to array of chars followed by termination character 
// char myword[] = "Hello";

// Expressions (once myword has already been declared as above), such as:
//myword = "Bye";
// myword[] = "Bye";
// as myword is already initialised, in ther are basically array, reinitialisation will not be valid anymore 




// In both cases, the array of characters myword is declared with a size of 6 elements of type char: the 5 characters that compose the word "Hello", plus a final null character ('\0'), which specifies the end of the sequence and that, in the second case, when using double quotes (") it is appended automatically.



#include<iostream>
#include<string> 

using namespace std;

int main() {
    char s1[20] = "Hello";
    char *s2 = "Hello"; 
    char *s3 = s1;

    for (auto i = 0; i < 5; i++) {
        cout << i << "=>" << s1[i] << ", ";
    }

    cout << endl;

    // another traversal -  string stores the null 
    // character at end 
    int i = 0;
    while ( s1[i] != '\0') {
        cout << s1[i] << ", ";
        i++;
    }
    cout << endl;


    // compare string 
    // In C++, there are several ways to compare strings, depending on whether you are using C-style strings (character arrays) or std::string objects.

    // strcmp - provide c style string comparison 
    // return 0 - if strings are equal 
    // return < 0 - if first is lexicographically smaller than the second one 
    // return > 0 - if first is lexicographically greater than the second one 

    if (strcmp(s1, s2)==0) {
        cout << "Both strings are equal" << endl;
    }

    // comparing two different string pointer 
    // You should not compare like this as if both are point to string litarl then their are chances that compiler might internally make single string litral and both pointer points to same pointer 
    if (s2 == s3) {
        cout << "Both pointers are equal" << endl;
    } else {
        cout << "Both string are not equal" << endl;
    }

    // You can compare two objects of string type using == or !=
    string so1 = "Hello";
    string so2 = "Hello";

    if (s1 == s2)
        cout << "Both String objects are equal" << endl;

    // you can use string.compare method to get the laxicographical information 

    cout << "Using string.compare object " << so1.compare(so2) << endl;  


    // How to compare string object with c-type string
    // so string object method also accept the c-type string as well 
    cout << (s1 == so1) << endl; 
    cout << (s2 == so1) << endl; 
    cout << (so1.compare(s1)) << endl;

    // you can also convert the string object to c-type string if required 
    cout << so1.c_str() << endl; 


    // traversing the string object 
    for (auto i = 0; i < so1.size(); i++) 
        cout << i << "=>" << so1[i] << endl;

    cout << endl;
    
    // traversal based on the null char
    // object string also ends with null character  
     i = 0;
    while (so1[i] != '\0')  {
        cout << so1[i] << ", ";
        i++;
    }
    cout << endl;

    // re assiging - value to string obj 
    so1 = "Bye";

    cout << so1 << endl;

    // converting c_str to string object 
    string so3 = s1; 

    // assignning from string ptr 
    string so4 = s2;
    cout << so3 << endl;
    cout << so4 << endl;



    // concatnation 
    cout << "Concatnation " << strcat(s1, s2) << endl;
    cout << "Concatnation Object " << so1 + so2 << endl;
    cout << "Concatnation Object " << so1.append(so2) << endl;
    
    // length 
    cout << "String length "<< strlen(s2) << endl;
    cout << "String length object " << so1 << " : " << so1.length() << endl;

    //substring 
    so1 = "Hello World";
    cout << "so1.substr(0,5) " << so1.substr(0,5) << endl;
    cout << "so1.substr(6) " << so1.substr(6) << endl; 


    // reverse 
    cout << "Reverse " << so1 << endl;
    reverse(so1.begin(), so1.end());
    cout << so1 << endl;

    char str[] = "Hello";
    reverse(str, str + strlen(str));  // exclude null terminator
    cout << str << endl;











    return 0; 
}

