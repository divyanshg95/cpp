#include<iostream>

using namespace std; 

struct movie_t {
    string name;
    int year;
} mine, yours, others[2];

void printMovie(movie_t m) {
    cout << m.name << " (" << ")" << endl; 
}

int main() {

    mine.name = "Maine Pyar Kiya";
    mine.year = 1998;

    cout << "Enter Movie Name" << endl;
    getline(cin, yours.name);
    cout << "Enter Year" << endl;
    cin >> yours.year;

    movie_t * other;
    
    for (int i = 0; i < 2; i++) {
        cout << "Enter "<< i+1 <<" other movie" << endl;
        getline(cin, others[i].name);
        cout << "Enter "<< i+1 <<  "movie year" << endl;
        cin >> others[i].year;
    }

    cout << "Mine Movie" << endl;
    printMovie(mine);
    cout << "Your Movie" << endl;
    printMovie(yours);
    cout << "Other Movies" << endl;
    for(int i = 0; i < 2; i++) {
        printMovie(others[i]);
    }

    other = &mine;

    cout << "Using Pointer"<< endl;
    cout << "Name "<< other->name << endl;
    cout << "Year " << other->year << endl;

    return 0;

}