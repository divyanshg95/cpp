#include<iostream>
#include<vector>

using namespace std; 

int main() {
    // using array for array 
    int rows = 3, cols = 4;
    int ** matrix = new int*[rows];
    for (int i = 0; i < rows; i++) {
        matrix[i] = new int[cols];
    }
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = 0;
        }
    }

    cout << "Array for Array" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << matrix[i][j] << ", ";
        }
        cout << endl;
    }

    // release memory 
    for (int i = 0; i < rows; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
    cout << "Released Memory " << endl;

    // Using single memory allowcation 
    int * matrix_f = new int[rows * cols];

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix_f[i*cols + j] = i+j;
        }
    } 

    cout << "Flat array" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << matrix_f[i * cols + j] << ", ";
        }
        cout << endl;
    }

    cout << "Vector Matrix"<< endl;
    // initialised vector to -1 
    vector<vector<int>> v(rows, vector<int>(cols, -1));
    for (auto& r: v) {
        for (auto & e: r) {
            cout << e << ", " ;
        }
        cout << endl;
    }

}