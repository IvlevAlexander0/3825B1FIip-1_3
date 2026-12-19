#pragma once
#include <string>
#include <vector>
#include <cmath>
#include <cctype>
#include <stdexcept>
#include <iostream>

template <class T>
class TStack {
private:
    std::vector<T> data;
public:
    TStack() {}
    TStack(const TStack& s) : data(s.data) {}

    void Push(const T& val) {
        data.push_back(val);
    }

    void Pop() {
        if (data.empty()) {
            throw std::out_of_range("Stack is empty");
        }
        data.pop_back();
    }

    T Top() const {
        if (data.empty()) {
            throw std::out_of_range("Stack is empty");
        }
        return data.back();
    }

    bool IsEmpty() const {
        return data.empty();
    }

    void Clear() {
        data.clear();
    }
};

class TPostfix {
private:
    std::string source;
    std::vector<std::string> postfix;
    std::vector<std::string> varNames;
    std::vector<double> varValues;
    std::vector<bool> varIsSet;

    bool IsDigit(char c) const {
        return std::isdigit(static_cast<unsigned char>(c)) != 0;
    }
    bool IsAlpha(char c) const {
        return std::isalpha(static_cast<unsigned char>(c)) != 0;
    }
    bool IsOperator(const std::string& s) const {
        return s == "+" || s == "-" || s == "*" || s == "/";
    }
    bool IsFunction(const std::string& s) const {
        return s == "exp";
    }
    int GetPriority(const std::string& s) const {
        if (s == "+" || s == "-") {
            return 10;
        }
        if (s == "*" || s == "/") {
            return 20;
        }
        if (s == "neg") {
            return 30;
        }
        if (IsFunction(s)) {
            return 40;
        }
        return 0;
    }
    bool HasVariable(const std::string& name) const {
        for (size_t i = 0; i < varNames.size(); ++i) {
            if (varNames[i] == name) {
                return true;
            }
        }
        return false;
    }
    void AddVariable(const std::string& name) {
        if (!HasVariable(name)) {
            varNames.push_back(name);
            varValues.push_back(0.0);
            varIsSet.push_back(false);
        }
    }
    int FindVariableIndex(const std::string& name) const {
        for (size_t i = 0; i < varNames.size(); ++i) {
            if (varNames[i] == name) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    void Parse() {
        size_t len = source.length();
        short parBalance = 0;
        bool expectOp = true;
        size_t lastOpPos = 0;
        size_t lastOpenParPos = 0;
        for (size_t i = 0; i < len; ) {
            if (source[i] == ' ') {
                i++;
                continue;
            }

            if (IsDigit(source[i]) || source[i] == '.') {
                if (!expectOp) {
                    throw std::invalid_argument("Missing operator at pos " + std::to_string(i));
                }
                short dots = 0;
                size_t start = i;
                while (i < len && (IsDigit(source[i]) || source[i] == '.')) {
                    if (source[i] == '.') {
                        dots++;
                    }
                    if (dots > 1) {
                        throw std::invalid_argument("Invalid number format at pos " + std::to_string(i));
                    }
                    i++;
                }
                if (source[start] == '.' || source[i - 1] == '.') {
                    throw std::invalid_argument("Invalid number format at pos " + std::to_string(start));
                }
                expectOp = false;
            }
            else if (IsAlpha(source[i])) {
                std::string word = "";
                while (i < len && IsAlpha(source[i])) {
                    word += source[i++];
                }

                if (IsFunction(word)) {
                    if (!expectOp) {
                        throw std::invalid_argument("Missing operator before function at pos " + std::to_string(i - word.length()));
                    }
                    size_t j = i;
                    while (j < len && source[j] == ' ') {
                        j++;
                    }
                    if (j >= len || source[j] != '(') {
                        throw std::invalid_argument("Function '" + word + "' must be followed by '(' at pos " + std::to_string(i));
                    }
                }
                else {
                    if (!expectOp) {
                        throw std::invalid_argument("Missing operator before variable at pos " + std::to_string(i - word.length()));
                    }
                    AddVariable(word);
                    expectOp = false;
                }
            }
            else if (source[i] == '+' || source[i] == '-' || source[i] == '*' || source[i] == '/') {
                if (expectOp) {
                    if (source[i] != '-') {
                        throw std::invalid_argument("Unexpected operator at pos " + std::to_string(i));
                    }
                }
                else {
                    expectOp = true;
                }
                lastOpPos = i;
                i++;
            }
            else if (source[i] == '(') {
                if (!expectOp) {
                    throw std::invalid_argument("Missing operator before '(' at pos " + std::to_string(i));
                }
                parBalance++;
                lastOpenParPos = i;
                i++;
            }
            else if (source[i] == ')') {
                if (expectOp) {
                    throw std::invalid_argument("Missing operand before ')' at pos " + std::to_string(i));
                }
                parBalance--;
                if (parBalance < 0) {
                    throw std::invalid_argument("Unmatched ')' at pos " + std::to_string(i));
                }
                i++;
                expectOp = false;
            }
            else {
                throw std::invalid_argument("Invalid character at pos " + std::to_string(i));
            }
        }

        if (expectOp && !source.empty()) {
            throw std::invalid_argument("Expression ends with operator at pos " + std::to_string(lastOpPos));
        }
        if (parBalance != 0) {
            throw std::invalid_argument("Unmatched '(' at pos " + std::to_string(lastOpenParPos));
        }
    }

    void ToPostfix() {
        TStack<std::string> stack;
        size_t len = source.length();
        bool expectOp = true;

        for (size_t i = 0; i < len; ) {
            if (source[i] == ' ') { i++; continue; }

            if (IsDigit(source[i]) || source[i] == '.') {
                std::string num = "";
                while (i < len && (IsDigit(source[i]) || source[i] == '.')) {
                    num += source[i++];
                }
                postfix.push_back(num);
                expectOp = false;
            }
            else if (IsAlpha(source[i])) {
                std::string word = "";
                while (i < len && IsAlpha(source[i])) {
                    word += source[i++];
                }
                if (IsFunction(word)) {
                    stack.Push(word);
                }
                else {
                    postfix.push_back(word);
                    expectOp = false;
                }
            }
            else if (source[i] == '+' || source[i] == '-' || source[i] == '*' || source[i] == '/') {
                if (expectOp && source[i] == '-') {
                    stack.Push("neg");
                }
                else {
                    while (!stack.IsEmpty() && stack.Top() != "(" &&
                        GetPriority(stack.Top()) >= GetPriority(std::string(1, source[i]))) {
                        postfix.push_back(stack.Top());
                        stack.Pop();
                    }
                    stack.Push(std::string(1, source[i]));
                    expectOp = true;
                }
                i++;
            }
            else if (source[i] == '(') {
                stack.Push("(");
                i++;
            }
            else if (source[i] == ')') {
                while (!stack.IsEmpty() && stack.Top() != "(") {
                    postfix.push_back(stack.Top());
                    stack.Pop();
                }
                if (!stack.IsEmpty()) {
                    stack.Pop();
                }
                if (!stack.IsEmpty() && IsFunction(stack.Top())) {
                    postfix.push_back(stack.Top());
                    stack.Pop();
                }
                i++;
                expectOp = false;
            }
        }
        while (!stack.IsEmpty()) {
            postfix.push_back(stack.Top());
            stack.Pop();
        }
    }

public:
    TPostfix(const std::string& expr = "") : source(expr) {
        if (expr.empty()) {
            throw std::invalid_argument("Empty expression");
        }
        Parse();
        ToPostfix();
    }

    std::string GetInfix() const { return source; }
    std::vector<std::string> GetVariables() const { return varNames; }

    std::string GetPostfix() const {
        std::string res = "";
        for (size_t i = 0; i < postfix.size(); ++i) {
            if (i > 0) {
                res += " ";
            }
            res += postfix[i];
        }
        return res;
    }

    void ReadVariables() {
        for (size_t i = 0; i < varNames.size(); ++i) {
            if (!varIsSet[i]) {
                std::cout << "Enter value for variable '" << varNames[i] << "': ";
                double val;
                if (!(std::cin >> val)) {
                    std::cin.clear();
                    std::cin.ignore(1000, '\n');
                    throw std::invalid_argument("Invalid input for variable " + varNames[i]);
                }
                varValues[i] = val;
                varIsSet[i] = true;
            }
        }
    }

    void SetVariable(const std::string& name, double value) {
        int idx = FindVariableIndex(name);
        if (idx < 0) {
            throw std::invalid_argument("Variable not found: " + name);
        }
        varValues[idx] = value;
        varIsSet[idx] = true;
    }

    double Evaluate() {
        TStack<double> stack;

        for (size_t i = 0; i < postfix.size(); ++i) {
            const std::string& token = postfix[i];

            if (IsDigit(token[0]) || token[0] == '.') {
                try {
                    stack.Push(std::stod(token));
                }
                catch (const std::exception&) {
                    throw std::invalid_argument("Invalid number: " + token);
                }
            }
            else if (token == "neg") {
                if (stack.IsEmpty()) {
                    throw std::invalid_argument("Missing operand for unary minus");
                }
                double val = stack.Top();
                stack.Pop();
                stack.Push(-val);
            }
            else if (IsFunction(token)) {
                if (stack.IsEmpty()) {
                    throw std::invalid_argument("Missing operand for " + token);
                }
                double val = stack.Top();
                stack.Pop();

                if (token == "exp") {
                    stack.Push(std::exp(val));
                }
            }
            else if (IsAlpha(token[0])) {
                int idx = FindVariableIndex(token);
                if (idx < 0 || !varIsSet[idx]) {
                    throw std::invalid_argument("Variable not set: " + token);
                }
                stack.Push(varValues[idx]);
            }
            else {
                if (stack.IsEmpty()) {
                    throw std::invalid_argument("Missing operand for " + token);
                }
                double right = stack.Top();
                stack.Pop();
                if (stack.IsEmpty()) {
                    throw std::invalid_argument("Missing operand for " + token);
                }
                double left = stack.Top();
                stack.Pop();

                if (token == "+") {
                    stack.Push(left + right);
                }
                else if (token == "-") {
                    stack.Push(left - right);
                }
                else if (token == "*") {
                    stack.Push(left * right);
                }
                else if (token == "/") {
                    if (right == 0.0) {
                        throw std::invalid_argument("Division by zero");
                    }
                    stack.Push(left / right);
                }
            }
        }

        if (stack.IsEmpty()) {
            throw std::invalid_argument("Invalid expression");
        }
        double result = stack.Top();
        stack.Pop();
        if (!stack.IsEmpty()) {
            throw std::invalid_argument("Too many operands");
        }
        return result;
    }
};