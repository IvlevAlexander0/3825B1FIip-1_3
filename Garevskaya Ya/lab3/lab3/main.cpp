#include <iostream>
#include <string>
#include <limits>
#include "tstack.h"
#include "tpostfix.h"

int main() {
    std::string expr;
    std::cout << "Enter expression: ";
    std::getline(std::cin >> std::ws, expr);

    try {
        TPostfix pf(expr);
        std::cout << "Original: " << pf.GetInfix() << "\n";
        std::cout << "Postfix:  " << pf.GetPostfix() << "\n";
        double result = pf.Calculate();
        std::cout << "Result:   " << result << "\n";
    }
    catch (const TPostfixError& e) {
        std::cerr << "Syntax error: " << e.what() << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }

    return 0;
}