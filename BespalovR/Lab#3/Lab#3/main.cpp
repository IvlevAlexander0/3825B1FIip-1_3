#include "TPostfix.h"
#include <iostream>
#include <string>

//Для очистки потока ввода от \n
static void SkipLine() {
    std::string dummy;
    std::getline(std::cin, dummy);
}
//Консольный интерфейс с основным функционалом, реализация через switch case
int main() {
    std::cout << "Expression evaluator (Reverse Polish Notation).\n";

    TPostfix postfix;
    bool hasExpression = false;

    while (true) {
        std::cout << "\n---------------- Menu ----------------\n"
            << " 1. Enter an arithmetic expression\n"
            << " 2. Show the original expression (infix)\n"
            << " 3. Build and show Reverse Polish Notation (RPN)\n"
            << " 4. Show parse errors\n"
            << " 5. Evaluate the expression\n"
            << " 6. Clear cached variable values\n"
            << " 0. Exit\n"
            << "--------------------------------------\n"
            << "Your choice: ";

        int choice = -1;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                std::cout << "\nEnd of input. Exiting.\n";
                break;
            }
            std::cin.clear();
            SkipLine();
            std::cout << "Invalid choice. Please try again.\n";
            continue;
        }
        SkipLine();

        switch (choice) {
        case 0:
            std::cout << "Exiting.\n";
            return 0;

        case 1: {
            std::cout << "Enter expression: ";
            std::string expr;
            std::getline(std::cin, expr);

            if (expr.empty() || expr.find_first_not_of(" \t\r\n") == std::string::npos) {
                std::cout << "Empty string — no expression given.\n";
                break;
            }
            postfix = TPostfix(expr);
            hasExpression = true;
            std::cout << "Expression saved: \"" << expr << "\"\n";
            break;
        }

        case 2:
            if (!hasExpression) {
                std::cout << "Enter an expression first (option 1).\n";
                break;
            }
            std::cout << "\nOriginal expression:\n" << postfix.GetInfix() << "\n";
            break;

        case 3: {
            if (!hasExpression) {
                std::cout << "Enter an expression first (option 1).\n";
                break;
            }
            std::cout << "\nReverse Polish Notation:\n";
            if (!postfix.ToPostfix()) {
                std::cout << "Failed to build RPN. Errors:\n"
                    << postfix.GetErrorsText() << "\n";
                break;
            }
            std::string rpn = postfix.GetPostfix();
            std::cout << (rpn.empty() ? "(empty)" : rpn) << "\n";
            break;
        }

        case 4: {
            if (!hasExpression) {
                std::cout << "Enter an expression first (option 1).\n";
                break;
            }
            std::cout << "\nParse errors:\n";
            bool ok = postfix.ToPostfix();
            std::string errs = postfix.GetErrorsText();
            if (ok) {
                std::cout << "No errors.\n";
            }
            else if (errs.empty()) {
                std::cout << "Parse failed, but error text is empty (internal error).\n";
            }
            else {
                std::cout << errs << "\n";
            }
            break;
        }

        case 5: {
            if (!hasExpression) {
                std::cout << "Enter an expression first (option 1).\n";
                break;
            }
            std::cout << "\nEvaluation:\n";
            if (postfix.GetPostfix().empty() && !postfix.ToPostfix()) {
                std::cout << "Failed to parse the expression:\n"
                    << postfix.GetErrorsText() << "\n";
                break;
            }
            try {
                double result = postfix.Calculate(std::cin, std::cout);
                std::cout << "\nResult: " << result << "\n";
            }
            catch (const std::exception& e) {
                std::cout << "\nEvaluation error: " << e.what() << "\n";
                std::cin.clear();
            }
            SkipLine();
            break;
        }

        case 6:
            postfix.ClearVariables();
            std::cout << "Cached variable values cleared.\n"
                << "They will be requested again on the next evaluation.\n";
            break;

        default:
            std::cout << "Unknown menu option: " << choice << "\n";
            break;
        }
    }

    return 0;
}