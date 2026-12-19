#include "TPostfix.h"
#include <iostream>
#include <string>

int main() {
    std::cout << "Enter an arithmetic expression (e.g. 2 + 3 * (x - 1)):\n";
    std::string expr;
    std::getline(std::cin, expr);

    try {
        TPostfix p(expr);
        std::cout << "\nOriginal expression: " << p.GetInfix() << "\n";
        std::cout << "Reverse Polish Notation: " << p.GetPostfix() << "\n";

        p.Validate();
        std::cout << "Validation: OK\n";

        auto vars = p.GetVariables();
        if (!vars.empty()) {
            std::cout << "Variables: ";
            for (auto& v : vars) std::cout << v << " ";
            std::cout << "\n";
        }

        double result = p.Calculate();
        std::cout << "Result: " << result << "\n";
    }
    catch (const std::exception& e) {
        std::cout << e.what() << "\n";
    }

    return 0;
}