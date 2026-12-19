#include <iostream>
#include <stdexcept>
#include <string>

#include "TPostfix.h"

int main() {
    std::cout << "Arithmetic expression calculator (supports the sin function)\n";
    std::cout << "Enter 'exit' for stop.\n\n";

    std::string expr;
    while (true) {
        std::cout << "Input expression: ";
        if (!std::getline(std::cin, expr)) {
            break;
        }
        if (expr == "exit") {
            break;
        }
        if (expr.empty()) {
            continue;
        }

        bool has_variables = false;

        try {
            TPostfix postfix(expr);
            has_variables = !postfix.GetVariables().empty();

            std::cout << "Infix form:  " << postfix.GetInfix() << "\n";
            std::cout << "Postfix form: " << postfix.GetPostfix() << "\n";

            double result = postfix.Calculate();
            std::cout << "Result: " << result << "\n\n";

            if (has_variables) {
                std::cin.ignore(10000, '\n');
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";

            if (has_variables) {
                std::cin.ignore(10000, '\n');
            }
        }
    }

    return 0;
}
