#pragma once
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "TStack.h"

class TPostfix {
    private: 
    std::string infix_;
    std::string postfix_;
    std::vector<std::string> post_;
    std::vector<std::string> varNames_;

    bool IsDigit(char c) const {
        return c >= '0' && c <= '9';
    }

    bool IsLetter(char c) const {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
    }

    int Priority(const std::string& op) const {
        if (op == "(") return 0;
        if (op == "+" || op == "-") return 1;
        if (op == "*" || op == "/") return 2;
        if (op == "~" || op == "sin") return 3;
        return -1;
    }

    void ToPostfix() {
        postfix_.clear();
        post_.clear();
        varNames_.clear();

        TStack<std::string> ops;
        TStack<size_t> bracketPos;

        bool expectOperand = true;
        bool allowUnary = true;

        size_t i = 0;
        while (i < infix_.size()) {
            char c = infix_[i];

            if (c == ' ' || c == '\n' || c == '\t') {
                ++i;
                continue;
            }

            if (IsDigit(c) || c == '.') {
                if(!expectOperand) {
                    throw std::invalid_argument(
                        "Operator missing before number at position " + std::to_string(i));
                }

                std::string num;
                int dots = 0;
                size_t start = i;

                while (i < infix_.size() && (IsDigit(infix_[i]) || infix_[i] == '.')) {
                    if (infix_[i] == '.') {
                        ++dots;
                        if (dots > 1) {
                            throw std::invalid_argument(
                                "Extra decimal point in a number at position " + std::to_string(i));
                        }
                    }
                    num += infix_[i];
                    ++i;
                }

                if (num.front() == '.' || num.back() == '.') {
                    throw std::invalid_argument(
                        "Incorrect number entry at the position " + std::to_string(start));
                }
                post_.push_back(num);
                expectOperand = false;
                allowUnary = false;
                continue;
            }

            if (IsLetter(c)) { 
                if(!expectOperand) {
                    throw std::invalid_argument(
                        "Operator missing before identifier at position " + std::to_string(i));
                }
                size_t start = i;
                std::string word;
                while (i < infix_.size() && (IsLetter(infix_[i]) || IsDigit(infix_[i]))) {
                    word += infix_[i];
                    ++i;
                }

                size_t j = i;

                while (j < infix_.size() && (infix_[j] == ' ' || infix_[j] == '\t')) {
                    ++j;
                }

                if (word == "sin") {
                    if (j >= infix_.size() || infix_[j] != '(') {
                        throw std::invalid_argument(
                            "After the 'sin' function, '(' is expected at position " + std::to_string(i));
                    }
                    ops.Push("sin");
                    allowUnary = false;
                } else {
                    if (j < infix_.size() && infix_[j] == '(') {
                        throw std::invalid_argument(
                            "Unknown function '" + word + "' at position " + std::to_string(start));
                    }
                    post_.push_back(word);

                    bool exist = false;
                    for (size_t k = 0; k < varNames_.size(); ++k) {
                        if (varNames_[k] == word) {
                            exist = true;
                            break; 
                        }
                    }

                    if (!exist) {
                        varNames_.push_back(word);
                    }

                    expectOperand = false;
                    allowUnary = false;
                }
                continue;
            }
            
            if (c == '(') {
                if (!expectOperand) {
                    throw std::invalid_argument(
                        "Operator missing before '(' at position " + std::to_string(i));
                }
                ops.Push("(");
                bracketPos.Push(i);
                allowUnary = true;
                ++i;
                continue;
            }

            if (c == ')') {
                if (expectOperand) {
                    throw std::invalid_argument(
                        "Empty parentheses or missing operand before ')' at position " + std::to_string(i));
                }
                if (bracketPos.IsEmpty()) {
                    throw std::invalid_argument(
                        "Extra closing parenthesis ')' at position " + std::to_string(i));
                }
                bracketPos.Pop();
                while(!ops.IsEmpty() && ops.Top() != "(") {
                    post_.push_back(ops.Pop());
                }
                ops.Pop();

                if (!ops.IsEmpty() && ops.Top() == "sin") {
                    post_.push_back(ops.Pop());
                }

                allowUnary = false;
                ++i;
                continue;
            }

            if (c == '+' || c == '-' || c == '*' || c =='/') {
                if(expectOperand) {
                    if (c == '-' && allowUnary) {
                        ops.Push("~");
                        allowUnary = false;
                        ++i;
                        continue;
                    }

                    if (c == '+' && allowUnary) {
                        allowUnary = false;
                        ++i;
                        continue;
                    }
                    throw std::invalid_argument(
                        "Unexpected operator '" + std::string(1, c) + "' at position " + std::to_string(i));
                }

                std::string op(1,c);
                while (!ops.IsEmpty() && Priority(ops.Top()) >= Priority(op)) {
                    post_.push_back(ops.Pop());
                }
                ops.Push(op);
                expectOperand = true;
                allowUnary = false;
                ++i;
                continue;
            }

            throw std::invalid_argument(
                "Invalid character '" + std::string(1, c) + "' at position " + std::to_string(i));
        
        }
         if (post_.empty() && ops.IsEmpty()) {
            throw std::invalid_argument("Empty expression");
        }
        if (!bracketPos.IsEmpty()) {
            throw std::invalid_argument(
                "Unclosed opening parenthesis '(' at position " + std::to_string(bracketPos.Top()));
        }
        if (expectOperand) {
            throw std::invalid_argument(
                "An expression cannot end with an operator (position " +
                std::to_string(infix_.size() - 1) + ")");
        }

        while (!ops.IsEmpty()) {
            post_.push_back(ops.Pop());
        }

        for (size_t k = 0; k < post_.size(); ++k) {
            if (k > 0) {
                postfix_ += " ";
            }
            postfix_ += post_[k];
        }
    }

    public: 
    TPostfix() = default;

    explicit TPostfix(const std::string& expr) : infix_(expr) {
        ToPostfix();
    }
    
    std::string GetInfix() const {
        return infix_;
    }

    std::string GetPostfix() const {
        return postfix_;
    }

    double Calculate(const std::vector<std::string>& names,
                     const std::vector<double>& values) const {
        if (post_.empty()) {
            throw std::invalid_argument("Expression not setted");
        }
        if (names.size() != values.size()) {
            throw std::invalid_argument("Amount of var names and values are not equal");
        }

        TStack<double> st;

        for (size_t i = 0; i < post_.size(); ++i) {
            const std::string& t = post_[i];

            if (IsDigit(t[0])) {
                st.Push(std::stod(t));
            } else if (IsLetter(t[0]) && t != "sin") {
                bool found = false;
                for (size_t k = 0; k < names.size(); ++k) {
                    if (names[k] == t) {
                        st.Push(values[k]);
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    throw std::invalid_argument("Variable value not setted '" + t + "'");
                }
            } else if (t == "~") {
                double a = st.Pop();
                st.Push(-a);
            } else if (t == "sin") {
                double a = st.Pop();
                st.Push(std::sin(a));
            } else {
                double b = st.Pop();
                double a = st.Pop();

                if (t == "+") {
                    st.Push(a + b);
                } else if (t == "-") {
                    st.Push(a - b);
                } else if (t == "*") {
                    st.Push(a * b);
                } else if (t == "/") {
                    if (std::abs(b) < 1e-9) {
                        throw std::invalid_argument("Division by zero");
                    }
                    st.Push(a / b);
                }
            }
        }
        return st.Pop();
    }

    const std::vector<std::string>& GetVariables() const {
        return varNames_;
    }

    double Calculate() const {
        if (post_.empty()) {
            throw std::invalid_argument("Expression not setted");
        }
        std::vector<double> values(varNames_.size());
        for (size_t i = 0; i < varNames_.size(); ++i) {
            std::cout << "Input variable value: " << varNames_[i] << ": ";
            if (!(std::cin >> values[i])) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                 throw std::invalid_argument(
                    "Invalid input value for variable '" + varNames_[i] + "'");
            }
        }

        return Calculate(varNames_, values);
    }
};

