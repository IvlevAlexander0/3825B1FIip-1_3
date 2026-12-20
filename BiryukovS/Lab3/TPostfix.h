#pragma once
#include <string>
#include <vector>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include "Stack.h"

using std::string;
using std::vector;

class TPostfix {
private:
    string infix;
    vector<string> postfix; 
    vector<string> varnames;
    vector<double> varvalues;

    int priority(const string& op) {
        if (op == "+" || op == "-") {
            return 1;
        }
        if (op == "*" || op == "/") {
            return 2;
        }
        if (op == "u-") {
            return 3;
        }
        return 0;
    }

    bool isbinaryop(const string& lit) {
        return lit == "+" || lit == "-" || lit == "*" || lit == "/";
    }

    bool isfunction(const string& lit) {
        return lit == "sin";
    }

    bool isoperand(const string& lit) {
        if (lit.empty()) {
            return false;
        }
        if ((lit[0] >= '0' && lit[0] <= '9') || lit[0] == '.') {
            return true;
        }
        return lit.size() == 1 && !isfunction(lit);
    }

    int findvariable(const string& name) const {
        for (int i = 0; i < (int)varnames.size(); ++i) {
            if (varnames[i] == name) {
                return i;
            }
        }
        return -1;
    }

public:
    TPostfix() : infix("") {}

    void setexpression(const string& s) {
        infix = s;
        postfix.clear();
        varnames.clear();
        varvalues.clear();
    }

    string getinfix() const {
        return infix;
    }

    string getpostfix() const {
        if (postfix.empty()) {
            throw std::runtime_error("postfix is not built");
        }
        string res;
        for (int i = 0; i < (int)postfix.size(); ++i) {
            if (i > 0) {
                res += ' ';
            }
            res += postfix[i];
        }
        return res;
    }

    void setvariable(const string& name, double val) {
        if (name.size() != 1 || !((name[0] >= 'a' && name[0] <= 'z') || (name[0] >= 'A' && name[0] <= 'Z'))) {
            throw std::invalid_argument("invalid variable name");
        }
        int idx = findvariable(name);
        if (idx >= 0) {
            varvalues[idx] = val;
        }
        else {
            varnames.push_back(name);
            varvalues.push_back(val);
        }
    }

    void topostfix() {
        postfix.clear();
        if (infix.empty()) {
            throw std::invalid_argument("empty expression");
        }

        Stack<string> ops(maxstacksize);
        int n = (int)infix.size();
        int i = 0;
        bool expectoperand = true;
        int lastopenpos = -1;

        while (i < n) {
            char c = infix[i];

            if (c == ' ') {
                ++i;
                continue;
            }

            if ((c >= '0' && c <= '9') || c == '.' || c == ',') {
                if (!expectoperand) {
                    throw std::invalid_argument("pos " + std::to_string(i) + ": extra operand");
                }
                int start = i;
                string lit;
                bool hassep = false;
                while (i < n) {
                    char ch = infix[i];
                    if (ch >= '0' && ch <= '9') {
                        lit += ch;
                        ++i;
                    }
                    else if (ch == '.' || ch == ',') {
                        if (hassep) {
                            throw std::invalid_argument("pos " + std::to_string(i) + ": repeated separator in number");
                        }
                        hassep = true;
                        lit += '.';
                        ++i;
                    }
                    else {
                        break;
                    }
                }
                if (lit.empty() || lit == ".") {
                    throw std::invalid_argument("pos " + std::to_string(start) + ": invalid number format");
                }
                postfix.push_back(lit);
                expectoperand = false;
                continue;
            }

            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
                int start = i;
                string name;
                while (i < n && ((infix[i] >= 'a' && infix[i] <= 'z') || (infix[i] >= 'A' && infix[i] <= 'Z'))) {
                    name += infix[i];
                    ++i;
                }
                if (isfunction(name)) {
                    if (!expectoperand) {
                        throw std::invalid_argument("pos " + std::to_string(start) + ": function without operand");
                    }
                    ops.push(name);
                    expectoperand = true;
                    continue;
                }
                if (name.size() != 1) {
                    throw std::invalid_argument("pos " + std::to_string(start) + ": unknown name");
                }
                if (!expectoperand) {
                    throw std::invalid_argument("pos " + std::to_string(start) + ": extra operand");
                }
                postfix.push_back(name);
                expectoperand = false;
                continue;
            }

            if (c == '(') {
                if (!expectoperand) {
                    throw std::invalid_argument("pos " + std::to_string(i) + ": bracket without operator");
                }
                ops.push("(");
                lastopenpos = i;
                expectoperand = true;
                ++i;
                continue;
            }
            if (c == ')') {
                if (expectoperand) {
                    throw std::invalid_argument("pos " + std::to_string(i) + ": empty brackets or operator before )");
                }
                bool found = false;
                while (!ops.isempty()) {
                    string top = ops.pop();
                    if (top == "(") {
                        found = true;
                        break;
                    }
                    postfix.push_back(top);
                }
                if (!found) {
                    throw std::invalid_argument("pos " + std::to_string(i) + ": extra closing bracket");
                }
                if (!ops.isempty() && isfunction(ops.topelem())) {
                    postfix.push_back(ops.pop());
                }
                expectoperand = false;
                ++i;
                continue;
            }

            if (c == '+' || c == '-' || c == '*' || c == '/') {
                string op(1, c);
                if (c == '-' && expectoperand) {
                    op = "u-";
                    ops.push(op);
                    expectoperand = true;
                    ++i;
                    continue;
                }
                if (expectoperand) {
                    throw std::invalid_argument("pos " + std::to_string(i) + ": operator without left operand");
                }
                while (!ops.isempty() && ops.topelem() != "(" && priority(ops.topelem()) >= priority(op)) {
                    postfix.push_back(ops.pop());
                }
                ops.push(op);
                expectoperand = true;
                ++i;
                continue;
            }
            throw std::invalid_argument("pos " + std::to_string(i) + ": unknown character");
        }
        while (!ops.isempty()) {
            string top = ops.pop();
            if (top == "(") {
                throw std::invalid_argument("pos " + std::to_string(lastopenpos) + ": unclosed bracket");
            }
            postfix.push_back(top);
        }
        if (expectoperand) {
            throw std::invalid_argument("expression is not finished with operand");
        }
    }

    double calc() {
        if (postfix.empty()) {
            throw std::runtime_error("postfix is not built");
        }
        Stack<double> st(maxstacksize);
        for (int i = 0; i < (int)postfix.size(); ++i) {
            const string& lit = postfix[i];
            if (isoperand(lit)) {
                if ((lit[0] >= '0' && lit[0] <= '9') || lit[0] == '.') {
                    st.push(std::stod(lit));
                }
                else {
                    int idx = findvariable(lit);
                    if (idx < 0) {
                        double v = 0;
                        std::cout << lit << " = ";
                        std::cin >> v;
                        varnames.push_back(lit);
                        varvalues.push_back(v);
                        st.push(v);
                    }
                    else {
                        st.push(varvalues[idx]);
                    }
                }
                continue;
            }
            if (lit == "sin") {
                if (st.isempty()) {
                    throw std::invalid_argument("not enough operands for sin");
                }
                double x = st.pop();
                st.push(std::sin(x));
                continue;
            }
            if (lit == "u-") {
                if (st.isempty()) {
                    throw std::invalid_argument("not enough operands for unary minus");
                }
                double x = st.pop();
                st.push(-x);
                continue;
            }
            if (isbinaryop(lit)) {
                if (st.isempty()) {
                    throw std::invalid_argument("not enough operands for operator");
                }
                double b = st.pop();
                if (st.isempty()) {
                    throw std::invalid_argument("not enough operands for operator");
                }
                double a = st.pop();
                if (lit == "+") {
                    st.push(a + b);
                }
                else if (lit == "-") {
                    st.push(a - b);
                }
                else if (lit == "*") {
                    st.push(a * b);
                }
                else {
                    if (b == 0.0) {
                        throw std::runtime_error("division by zero");
                    }
                    st.push(a / b);
                }
                continue;
            }
            throw std::invalid_argument("invalid literal in postfix");
        }
        if (st.isempty()) {
            throw std::invalid_argument("empty postfix");
        }
        double result = st.pop();
        if (!st.isempty()) {
            throw std::invalid_argument("extra literals in postfix");
        }
        return result;
    }
};