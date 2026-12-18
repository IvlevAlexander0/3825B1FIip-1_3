#include "TPostfix.h"
#include "TStack.h"
#include <sstream>
#include <iostream>
#include <cctype>
#include <cmath>

TPostfix::TPostfix(const std::string& expr) : infix_(expr) {
    ToPostfix();
}

bool TPostfix::IsOperator(char c) const {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

bool TPostfix::IsFunction(const std::string& s) const {
    return s == "exp";
}

int TPostfix::Priority(char op) const {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

std::vector<std::string> TPostfix::GetVariables() const {
    return variables_;
}

void TPostfix::Validate() const {
    if (infix_.empty())
        throw std::runtime_error("Error: empty expression");

    int balance = 0;
    for (size_t i = 0; i < infix_.size(); ++i) {
        char c = infix_[i];
        if (c == '(') balance++;
        else if (c == ')') {
            balance--;
            if (balance < 0)
                throw std::runtime_error("Error: extra closing bracket at position " + std::to_string(i));
        }
        else if (!IsDigit(c) && !IsLetter(c) && !IsOperator(c) &&
            c != '.' && c != '(' && c != ')' && c != ' ' && c != '\t') {
            throw std::runtime_error("Error: invalid character '" + std::string(1, c) +
                "' at position " + std::to_string(i));
        }
    }
    if (balance != 0)
        throw std::runtime_error("Error: unbalanced parentheses");

    bool expectOperand = true;
    size_t i = 0;
    while (i < infix_.size()) {
        char c = infix_[i];
        if (c == ' ' || c == '\t') { i++; continue; }

        if (expectOperand) {
            if (IsDigit(c) || c == '.') {
                int dots = 0;
                size_t start = i;
                while (i < infix_.size() && (IsDigit(infix_[i]) || infix_[i] == '.')) {
                    if (infix_[i] == '.') {
                        dots++;
                        if (dots > 1)
                            throw std::runtime_error(
                                "Error: multiple decimal points in number at position " +
                                std::to_string(i));
                    }
                    i++;
                }
                if (i - start == 1 && infix_[start] == '.')
                    throw std::runtime_error(
                        "Error: invalid number '.' at position " + std::to_string(start));
                expectOperand = false;
                continue;
            }
            if (IsLetter(c)) {
                size_t start = i;
                while (i < infix_.size() && IsLetter(infix_[i])) i++;
                std::string word = infix_.substr(start, i - start);
                if (IsFunction(word)) {
                    while (i < infix_.size() && (infix_[i] == ' ' || infix_[i] == '\t')) i++;
                    if (i >= infix_.size() || infix_[i] != '(')
                        throw std::runtime_error("Error: expected '(' after function '" + word +
                            "' at position " + std::to_string(i));
                }
                else {
                    expectOperand = false;
                }
                continue;
            }
            if (c == '(') {
                i++;
                continue;
            }
            if (c == '-' || c == '+') {
                size_t j = i;
                while (j > 0 && (infix_[j - 1] == ' ' || infix_[j - 1] == '\t')) j--;
                bool allowedUnary = (j == 0) || (infix_[j - 1] == '(');
                if (!allowedUnary) {
                    throw std::runtime_error(
                        "Error: unary '" + std::string(1, c) +
                        "' is allowed only at the beginning or after '(' at position " +
                        std::to_string(i));
                }
                i++;
                continue;
            }
            throw std::runtime_error("Error: expected operand at position " + std::to_string(i));
        }
        else {
            if (IsOperator(c)) {
                expectOperand = true;
                i++;
                continue;
            }
            if (c == ')') {
                i++;
                continue;
            }
            throw std::runtime_error("Error: unexpected character '" + std::string(1, c) +
                "' at position " + std::to_string(i));
        }
    }
    if (expectOperand)
        throw std::runtime_error("Error: expression ends with an operator");
}

void TPostfix::ToPostfix() {
    postfix_.clear();
    variables_.clear();

    TStack<char> ops;
    std::string token;

    auto flushToken = [&]() {
        if (token.empty()) return;
        if (IsFunction(token)) {
            ops.Push('E');
        }
        else {
            postfix_ += token + " ";
            if (IsLetter(token[0])) {
                bool found = false;
                for (auto& v : variables_) if (v == token) { found = true; break; }
                if (!found) variables_.push_back(token);
            }
        }
        token.clear();
        };

    for (size_t i = 0; i < infix_.size(); ++i) {
        char c = infix_[i];

        if (c == ' ' || c == '\t') { flushToken(); continue; }

        if (IsDigit(c) || c == '.') {
            token += c;
            continue;
        }

        if (IsLetter(c)) {
            token += c;
            continue;
        }

        flushToken();

        if (c == '(') {
            ops.Push('(');
        }
        else if (c == ')') {
            while (!ops.IsEmpty() && ops.Top() != '(') {
                char op = ops.Top(); ops.Pop();
                if (op == 'E') postfix_ += "exp ";
                else postfix_ += std::string(1, op) + " ";
            }
            if (!ops.IsEmpty()) {
                ops.Pop();
                if (!ops.IsEmpty() && ops.Top() == 'E') {
                    ops.Pop();
                    postfix_ += "exp ";
                }
            }
        }
        else if (IsOperator(c)) {
            bool unary = false;
            if (c == '-' || c == '+') {
                size_t j = i;
                while (j > 0 && (infix_[j - 1] == ' ' || infix_[j - 1] == '\t')) j--;
                if (j == 0 || infix_[j - 1] == '(') {
                    unary = true;
                }
            }

            if (unary) {
                if (c == '-') {
                    ops.Push('~');
                }
            }
            else {
                while (!ops.IsEmpty() && ops.Top() != '(' &&
                    (Priority(ops.Top()) >= Priority(c) || ops.Top() == '~' || ops.Top() == 'E')) {
                    char op = ops.Top(); ops.Pop();
                    if (op == '~') postfix_ += "~ ";
                    else if (op == 'E') postfix_ += "exp ";
                    else postfix_ += std::string(1, op) + " ";
                }
                ops.Push(c);
            }
        }
    }

    flushToken();

    while (!ops.IsEmpty()) {
        char op = ops.Top(); ops.Pop();
        if (op == '(') continue;
        if (op == '~') postfix_ += "~ ";
        else if (op == 'E') postfix_ += "exp ";
        else postfix_ += std::string(1, op) + " ";
    }
}

double TPostfix::Calculate() {
    return Calculate({});
}

double TPostfix::Calculate(const std::map<std::string, double>& values) {
    Validate();

    std::map<std::string, double> vars = values;

    for (const auto& name : variables_) {
        if (vars.find(name) == vars.end()) {
            std::cout << "Enter value for variable " << name << ": ";
            double val;
            std::cin >> val;
            vars[name] = val;
        }
    }

    TStack<double> st;
    std::istringstream iss(postfix_);
    std::string token;

    while (iss >> token) {
        if (token == "+" || token == "-" || token == "*" || token == "/") {
            if (st.Size() < 2)
                throw std::runtime_error("Calculation error: not enough operands");
            double b = st.Top(); st.Pop();
            double a = st.Top(); st.Pop();
            double r = 0;
            if (token == "+") r = a + b;
            else if (token == "-") r = a - b;
            else if (token == "*") r = a * b;
            else {
                if (b == 0) throw std::runtime_error("Error: division by zero");
                r = a / b;
            }
            st.Push(r);
        }
        else if (token == "~") {
            if (st.IsEmpty())
                throw std::runtime_error("Calculation error: unary minus without operand");
            double a = st.Top(); st.Pop();
            st.Push(-a);
        }
        else if (token == "exp") {
            if (st.IsEmpty())
                throw std::runtime_error("Calculation error: exp without argument");
            double a = st.Top(); st.Pop();
            st.Push(std::exp(a));
        }
        else {
            bool isNumber = true;
            for (char c : token) {
                if (!IsDigit(c) && c != '.') { isNumber = false; break; }
            }
            if (isNumber) {
                st.Push(std::stod(token));
            }
            else {
                auto it = vars.find(token);
                if (it == vars.end())
                    throw std::runtime_error("Error: unknown variable " + token);
                st.Push(it->second);
            }
        }
    }

    if (st.Size() != 1)
        throw std::runtime_error("Calculation error: invalid expression");

    return st.Top();
}