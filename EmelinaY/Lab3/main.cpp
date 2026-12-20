#include "TPostfix.h"
#include <iostream>

int main() {
    try {
        std::string expr;
        std::cout << "Enter expression: ";
        std::getline(std::cin, expr);

        TPostfix p(expr);

        std::cout << "Infix: " << p.GetInfix() << "\n";
        std::cout << "Postfix: " << p.GetPostfix() << "\n";

        p.ReadVariables();

        std::cout << "Result: " << p.Evaluate() << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
    return 0;
}