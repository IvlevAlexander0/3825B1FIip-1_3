#include <iostream>
#include <stdexcept>
#include <string>
#include "C:\Users\Ivan\source\repos\Lab3-Test\Post.h"

using namespace std;

int main()
{
    string ex = "";
    char c = '1';
    TPostfix calc;
    bool fl = true;

    while (fl) {
        cout << "Select an action:\n" << "1) Write / rewrite the expression\n" << "2) Return the original expression\n"
            << "3) Return the expression as Reverse Polish Notation\n"
            << "4) Calculate the expression's value\n";
        cin >> c;
        cin.ignore(10000, '\n');

        try {
            switch (c) {
            case '1':
                cout << "Enter expression: ";
                cin.ignore();
                getline(cin, ex);
                calc = TPostfix(ex);
                cout << "Expression has been written successfully.\n";
                break;
            case '2':
                cout << "Infix: " << calc.getInfix() << '\n';
                break;
            case '3':
                cout << "Postfix: " << calc.getPostfix() << '\n';
                break;
            case '4':
                cout << "Result: " << calc.calculate() << '\n';
                break;
            default:
                fl = false;
                break;
            }
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    }
    return 0;
}
