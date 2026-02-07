#include<iostream>
#include<cstring>

using namespace std;


// trying out unique_ptr which alloes clas sot behave in RAII principals 
class  MyResource {
    // unique ptr
    unique_ptr<char []> myString;
    public:
    MyResource() {
        cout << "Creating object" << endl;
        // you can use strlen (char *) - for finding the string length 
        myString.reset(new char[10]);
        strcpy(myString.get(), "Hello" );
    }

    void print() {
        cout << "My String" << myString << endl;
    }

    ~MyResource() {
        cout << "Releasing memory : Cleaning Object" << endl;
        // no need to create the resource as that would be cleaned automatically 
    }
};




int main() {

    // creating unique_ptr
    unique_ptr<int> ptr1 = make_unique<int>(100);
    cout << "ptr1 :" << ptr1 << ", *ptr: " << *ptr1 << endl;

    // accessing raw ptr 
    cout << "raw ptr (ptr1.get())" << ptr1.get() << endl;


    // changinge ownership of unique ptr 
    cout << "Moved pointer, ptr1 will be nullptr, ptr2 will be having ownership" << endl;
    unique_ptr<int> ptr2 = move(ptr1); 
    cout << "ptr1 :" << ptr1 << endl;

    cout << "ptr2 :" << ptr2 << ", *ptr2: " << *ptr2 << endl;


    // create object and transfer ownership to unique_ptr
    unique_ptr<MyResource> obj = make_unique<MyResource>();
    obj->print();
    unique_ptr<MyResource> obj1 = move(obj);
    obj1->print();




    return 0;

}