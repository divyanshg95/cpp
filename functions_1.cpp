#include<iostream>

using namespace std; 

enum OP {
    add,
    sub,
    div,
    mul
};

int calculator(float a, float b, OP op) {
    switch(op){
        case OP::add:
            return a + b;
            break;
        case OP::sub:
            return a - b;
            break;
        case OP::div:
            return a / b;
            break;
        case OP::mul:
            return a * b;
            break;
        
        default :
            cout << "Unsupported operator selected" << endl;
    }
}


int main() {
    while (true) {
        int selectOp;
        float result = 0;
        int operand1, operand2;

        cout <<"Welcome to Super Computer" << endl;
        cout << "Select Operation" << endl;
        cout << "1. Add" << endl;
        cout << "2. Sub" << endl;
        cout << "3. Mul" << endl;
        cout << "4. Div" << endl;
        cout << "5. Exit" << endl;

        cin >> selectOp;

        if (selectOp == 5) 
            exit(0);
        

        cout << "Enter Operand 1" << endl;
        cin >> operand1;
        cout << "Enter Operand 2" << endl;
        cin >> operand2;

        
        if (selectOp == 1) {
            result = calculator(operand1, operand2, OP::add);
        } else if (selectOp == 2) {
            result = calculator(operand1, operand2, OP::sub);
        } else if (selectOp == 3) {
            result = calculator(operand1, operand2, OP::div);
        } else {
            result = calculator(operand1, operand2, OP::mul);
        }


        cout << "Final Result " << result << endl;
        cout << "Thank You \n" << endl;
            

    }
    return 0;
}