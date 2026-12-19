#include "TPostfix.h"
#include "TStack.h"
#include <sstream>
#include <cmath>
#include <iostream>
#include <cctype>

TPostfix::TPostfix(const std::string& expr) : infix(expr) {}

bool TPostfix::IsOperator(char c) const {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int TPostfix::GetPriority(char op) const {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

bool TPostfix::IsVariableStart(char c) const {
    return std::isalpha(static_cast<unsigned char>(c));
}

bool TPostfix::IsVariableChar(char c) const {
    return std::isalpha(static_cast<unsigned char>(c)) || std::isdigit(static_cast<unsigned char>(c));
}

void TPostfix::ToPostfix() {
    postfix.clear();
    TStack<char> stack;
    bool expectOperand = true;

    for (size_t i = 0; i < infix.length(); ++i) {
        char c = infix[i];
        if (c == ' ') continue;

        // обработка унарного минуса
        if (c == '-' && expectOperand) {
            stack.Push('~'); 
            continue; 
        }

        // обработка функции ln
        if (c == 'l' && i + 1 < infix.length() && infix[i + 1] == 'n') {
            bool isLnFunction = true;
            if (i + 2 < infix.length()) {
                char next = infix[i + 2];
                if (std::isalpha(static_cast<unsigned char>(next))) {
                    isLnFunction = false;
                }
            }
            if (isLnFunction) {
                if (!expectOperand) {
                    throw std::invalid_argument("Error at pos " + std::to_string(i) + ": missing operator before 'ln'");
                }
                stack.Push('L');
                i++;
                expectOperand = true;
                continue;
            }
        }

        // обработка операндов
        if (std::isdigit(static_cast<unsigned char>(c)) || IsVariableStart(c)) {
            if (!expectOperand) {
                throw std::invalid_argument("Error at pos " + std::to_string(i) +
                    ": missing operator between operands");
            }

            std::string operand;
            int dotCount = 0;
            bool isNumber = std::isdigit(static_cast<unsigned char>(c));

            while (i < infix.length() &&
                (std::isdigit(static_cast<unsigned char>(infix[i])) ||
                    infix[i] == '.' || IsVariableChar(infix[i]))) {
                if (isNumber && IsVariableStart(infix[i])) {
                    throw std::invalid_argument("Error at pos " + std::to_string(i) + ": letter inside number");
                }
                if (infix[i] == '.') {
                    if (!isNumber) {
                        throw std::invalid_argument("Error at pos " + std::to_string(i) + ": dot in variable name");
                    }
                    ++dotCount;
                    if (dotCount > 1) {
                        throw std::invalid_argument("Error at pos " + std::to_string(i) + ": multiple dots in number");
                    }
                }
                operand += infix[i++];
            }
            --i;

            if (isNumber && !operand.empty() && operand.back() == '.') {
                throw std::invalid_argument("Error at pos " + std::to_string(i) + ": number cannot end with a dot");
            }

            postfix += operand + " ";
            expectOperand = false;
            continue;
        }
            
        // скобки
        if (c == '(') {
            if (!expectOperand) {
                throw std::invalid_argument("Error at pos " + std::to_string(i) + ": missing operator before '('");
            }
            stack.Push(c);
            expectOperand = true;
            continue;
        }
        else if (c == ')') {
            if (expectOperand) throw std::invalid_argument("Error at pos " + std::to_string(i) + ": empty parentheses");
            bool found = false;
            while (!stack.IsEmpty()) {
                char top = stack.Pop();
                if (top == '(') { found = true; break; }
                postfix += top;
                postfix += " ";
            }
            if (!found) throw std::invalid_argument("Error at pos " + std::to_string(i) + ": mismatched parentheses");
            if (!stack.IsEmpty() && stack.Top() == 'L') {
                postfix += "ln ";
                stack.Pop();
            }
            expectOperand = false;
        }
        
        //бинарные операторы
        else if (IsOperator(c)) {
            if (expectOperand) throw std::invalid_argument("Error at pos " + std::to_string(i) + ": unexpected operator");
            
            int currentPriority = GetPriority(c);
            while (!stack.IsEmpty() && stack.Top() != '(' && 
                  (stack.Top() == 'L' || GetPriority(stack.Top()) >= currentPriority || stack.Top() == '~')) {
                char top = stack.Pop();
                if (top == 'L') postfix += "ln ";
                else {
                    postfix += top;
                    postfix += " ";
                }
            }
            stack.Push(c);
            expectOperand = true;
        }
        else {
            throw std::invalid_argument("Error at pos " + std::to_string(i) + ": unknown character");
        }
    }

    if (expectOperand && !infix.empty()) {
        throw std::invalid_argument("Error at pos " + std::to_string(infix.length()) + ": expression ends unexpectedly");
    }

    while (!stack.IsEmpty()) {
        char top = stack.Pop();
        if (top == '(') throw std::invalid_argument("Error at pos " + std::to_string(infix.length()) + ": mismatched parentheses");
        if (top == 'L') postfix += "ln ";
        else {
            postfix += top;
            postfix += " ";
        }
    }
    if (!postfix.empty()) postfix.pop_back();
}

void TPostfix::SetVariable(const std::string& name, double value) {
    variables[name] = value;
}

void TPostfix::ClearVariables() {
    variables.clear();
}

double TPostfix::Calculate() {
    if (postfix.empty()) ToPostfix();

    TStack<double> stack;
    std::istringstream iss(postfix);
    std::string token;

    while (iss >> token) {
        if (token == "+") {
            double b = stack.Pop(); double a = stack.Pop();
            stack.Push(a + b);
        }
        else if (token == "-") {
            double b = stack.Pop(); double a = stack.Pop();
            stack.Push(a - b);
        }
        else if (token == "*") {
            double b = stack.Pop(); double a = stack.Pop();
            stack.Push(a * b);
        }
        else if (token == "/") {
            double b = stack.Pop(); double a = stack.Pop();
            if (b == 0) throw std::runtime_error("Division by zero");
            stack.Push(a / b);
        }
        else if (token == "~") {
            double a = stack.Pop();
            stack.Push(-a);
        }
        else if (token == "ln") {
            double a = stack.Pop();
            if (a <= 0) throw std::runtime_error("ln of non-positive number");
            stack.Push(std::log(a));
        }
        else if (std::isdigit(static_cast<unsigned char>(token[0])) || token[0] == '.') {
            stack.Push(std::stod(token));
        }
        else {
            if (variables.find(token) == variables.end()) {
                std::cout << "Enter value for " << token << ": ";
                double val;
                std::cin >> val;
                variables[token] = val;
            }
            stack.Push(variables[token]);
        }
    }

    if (stack.GetSize() != 1) throw std::runtime_error("Invalid expression");
    return stack.Pop();
}