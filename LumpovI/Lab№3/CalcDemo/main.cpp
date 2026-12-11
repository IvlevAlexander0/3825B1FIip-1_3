#include <iostream>
#include <string>
#include "TPostfix.h"

void clearInput() {
    std::cin.clear();
    std::cin.ignore(10000, '\n');
}

int main() {

    std::cout << "========== ARITHMETIC EXPRESSION EVALUATOR ==========\n";
    std::cout << "Type 'exit' to quit.\n\n";

    std::string input;
    while (true) {
        std::cout << "Enter expression: ";
        std::getline(std::cin, input);

        if (input == "exit" || input == "quit") {
            break;
        }

        if (input.empty()) {
            continue;
        }

        try {
            TPostfix expr(input);

            std::cout << "\n1. Original expression: " << expr.GetInfix() << "\n";

            expr.ToPostfix();

            std::cout << "2. Postfix form: " << expr.GetPostfix() << "\n";

            std::cout << "3. Calculation:\n";
            double result = expr.Calculate();

            std::cout << "\nResult: " << result << "\n";
            std::cout << "=====================================================\n\n";

        }
        catch (const std::invalid_argument& e) {
            std::cerr << "\nSYNTAX ERROR: " << e.what() << "\n";
            std::cerr << "Please check the expression and try again.\n";
            std::cout << "=====================================================\n\n";
        }
        catch (const std::runtime_error& e) {
            std::cerr << "\nEVALUATION ERROR: " << e.what() << "\n";
            std::cerr << "Mathematical operation is not possible.\n";
            std::cout << "=====================================================\n\n";
        }
        catch (const std::exception& e) {
            std::cerr << "\nERROR: " << e.what() << "\n";
            std::cout << "=====================================================\n\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}