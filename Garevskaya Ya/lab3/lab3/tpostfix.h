#pragma once

#include <string>
#include <vector>
#include <map>
#include <set>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <cctype>
#include <iostream>
#include "tstack.h"

struct TParseError {
    std::string message;
    int pos;
};

class TPostfixError : public std::invalid_argument {
private:
    int pos;
public:
    TPostfixError(const std::string& msg, int p)
        : std::invalid_argument(msg + " at position " + std::to_string(p)), pos(p) {}
    int GetPos() const { return pos; }
};

class TPostfix {
private:
    std::string infix;
    std::vector<std::string> tokens;
    std::vector<std::string> rpn;
    std::vector<TParseError> errors;

    struct LexToken {
        std::string value;
        int pos;
        int type;
    };

    static bool IsFunction(const std::string& s) {
        return s == "sin" || s == "cos" || s == "ln" || s == "exp";
    }

    static bool IsOperator(const std::string& s) {
        return s == "+" || s == "-" || s == "*" || s == "/" || s == "u-";
    }

    static bool IsNumber(const std::string& s) {
        if (s.empty()) return false;
        bool dot = false;
        for (char c : s) {
            if (c == '.') {
                if (dot) return false;
                dot = true;
            }
            else if (!std::isdigit(static_cast<unsigned char>(c))) {
                return false;
            }
        }
        return true;
    }

    static int Precedence(const std::string& op) {
        if (op == "sin" || op == "cos" || op == "ln" || op == "exp") return 4;
        if (op == "u-") return 3;
        if (op == "*" || op == "/") return 2;
        if (op == "+" || op == "-") return 1;
        return 0;
    }

    void Tokenize() {
        tokens.clear();
        errors.clear();
        int n = static_cast<int>(infix.size());
        int i = 0;

        while (i < n) {
            if (std::isspace(static_cast<unsigned char>(infix[i]))) {
                ++i;
                continue;
            }
            char c = infix[i];

            if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
                int start = i;
                int dots = 0;
                while (i < n && (std::isdigit(static_cast<unsigned char>(infix[i])) || infix[i] == '.')) {
                    if (infix[i] == '.') ++dots;
                    ++i;
                }
                if (dots > 1) {
                    throw TPostfixError("Invalid number format", start);
                }
                if (i == start + 1 && infix[start] == '.') {
                    throw TPostfixError("Invalid number format", start);
                }
                tokens.push_back(infix.substr(start, i - start));
            }
            else if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
                int start = i;
                while (i < n && (std::isalnum(static_cast<unsigned char>(infix[i])) || infix[i] == '_')) {
                    ++i;
                }
                tokens.push_back(infix.substr(start, i - start));
            }
            else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')') {
                tokens.push_back(std::string(1, c));
                ++i;
            }
            else {
                throw TPostfixError(std::string("Invalid character '") + c + "'", i);
            }
        }
    }

    void BuildRPN() {
        rpn.clear();
        Tokenize();
        if (tokens.empty()) {
            throw TPostfixError("Empty expression", 0);
        }

        TStack<std::string> opStack(10000);
        bool expectOperand = true;
        int lastEndPos = static_cast<int>(infix.size()) - 1;

        int n = static_cast<int>(tokens.size());
        int searchPos = 0;

        for (int i = 0; i < n; ++i) {
            std::string tok = tokens[i];
            int pos = static_cast<int>(infix.find(tok, searchPos));
            searchPos = pos + static_cast<int>(tok.size());
            lastEndPos = pos;

            if (IsNumber(tok)) {
                if (!expectOperand) {
                    throw TPostfixError("Missing operator before number", pos);
                }
                rpn.push_back(tok);
                expectOperand = false;
            }
            else if (IsFunction(tok)) {
                if (!expectOperand) {
                    throw TPostfixError("Missing operator before function", pos);
                }
                if (i + 1 >= n || tokens[i + 1] != "(") {
                    throw TPostfixError("Expected '(' after function", pos);
                }
                opStack.Push(tok);
                expectOperand = true;
            }
            else if (tok == "(") {
                if (!expectOperand) {
                    throw TPostfixError("Missing operator before '('", pos);
                }
                opStack.Push(tok);
                expectOperand = true;
            }
            else if (tok == ")") {
                if (expectOperand) {
                    throw TPostfixError("Missing operand before ')'", pos);
                }
                bool foundOpen = false;
                while (!opStack.IsEmpty() && opStack.Top() != "(") {
                    rpn.push_back(opStack.Pop());
                }
                if (!opStack.IsEmpty() && opStack.Top() == "(") {
                    opStack.Pop();
                    foundOpen = true;
                }
                if (!foundOpen) {
                    throw TPostfixError("Unmatched ')'", pos);
                }
                if (!opStack.IsEmpty() && IsFunction(opStack.Top())) {
                    rpn.push_back(opStack.Pop());
                }
                expectOperand = false;
            }
            else if (IsOperator(tok)) {
                if (tok == "-" && expectOperand) {
                    opStack.Push("u-");
                }
                else {
                    if (expectOperand) {
                        throw TPostfixError("Missing operand before operator '" + tok + "'", pos);
                    }
                    while (!opStack.IsEmpty() && opStack.Top() != "(" &&
                        Precedence(opStack.Top()) >= Precedence(tok)) {
                        rpn.push_back(opStack.Pop());
                    }
                    opStack.Push(tok);
                    expectOperand = true;
                }
            }
            else {
                if (!expectOperand) {
                    throw TPostfixError("Missing operator before variable '" + tok + "'", pos);
                }
                rpn.push_back(tok);
                expectOperand = false;
            }
        }

        if (expectOperand) {
            throw TPostfixError("Missing operand at end of expression", lastEndPos);
        }

        while (!opStack.IsEmpty()) {
            std::string top = opStack.Pop();
            if (top == "(") {
                throw TPostfixError("Unmatched '('", static_cast<int>(infix.find('(')));
            }
            rpn.push_back(top);
        }
    }

public:
    TPostfix() : infix("") {}
    explicit TPostfix(const std::string& expr) : infix(expr) {}

    void SetInfix(const std::string& expr) {
        infix = expr;
    }

    std::string GetInfix() const {
        return infix;
    }

    std::string GetPostfix() {
        BuildRPN();
        std::string res;
        for (size_t i = 0; i < rpn.size(); ++i) {
            if (i > 0) res += ' ';
            res += rpn[i];
        }
        return res;
    }

    double Calculate() {
        return Calculate(std::map<std::string, double>());
    }

    double Calculate(const std::map<std::string, double>& knownVars) {
        BuildRPN();
        std::map<std::string, double> vars = knownVars;
        TStack<double> st(10000);

        for (const std::string& tok : rpn) {
            if (IsNumber(tok)) {
                st.Push(std::stod(tok));
            }
            else if (tok == "u-") {
                double a = st.Pop();
                st.Push(-a);
            }
            else if (tok == "+" || tok == "-" || tok == "*" || tok == "/") {
                double b = st.Pop();
                double a = st.Pop();
                if (tok == "+") st.Push(a + b);
                else if (tok == "-") st.Push(a - b);
                else if (tok == "*") st.Push(a * b);
                else {
                    if (b == 0.0) throw std::domain_error("Division by zero");
                    st.Push(a / b);
                }
            }
            else if (IsFunction(tok)) {
                double a = st.Pop();
                if (tok == "sin") st.Push(std::sin(a));
                else if (tok == "cos") st.Push(std::cos(a));
                else if (tok == "ln") {
                    if (a <= 0.0) throw std::domain_error("ln domain error");
                    st.Push(std::log(a));
                }
                else if (tok == "exp") {
                    st.Push(std::exp(a));
                }
            }
            else {
                if (vars.find(tok) == vars.end()) {
                    std::cout << "Enter value for " << tok << ": ";
                    double val;
                    if (!(std::cin >> val)) {
                        throw std::runtime_error("Input error for variable " + tok);
                    }
                    vars[tok] = val;
                }
                st.Push(vars[tok]);
            }
        }

        if (st.GetSize() != 1) {
            throw std::runtime_error("Invalid expression evaluation");
        }
        return st.Pop();
    }
};