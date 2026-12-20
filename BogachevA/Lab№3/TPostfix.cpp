#include "TPostfix.h"
#include <cctype>
#include <cmath>
bool TPostfix::IsOperator(char ch) const {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}
bool TPostfix::IsFunction(const std::string& str) const {
    return str == "cos";
}
int TPostfix::Priority(char op) const {
    if (op == '~') { 
        return 3; 
    }
    if (op == '*' || op == '/') {
        return 2; 
    }
    if (op == '+' || op == '-') {
        return 1; 
    }
    return 0;
}
TPostfix::TPostfix() {
    Formula = "";
    Postfix = "";
}
TPostfix::TPostfix(const std::string& formula) {
    SetFormula(formula);
}
void TPostfix::SetFormula(const std::string& formula) {
    if (formula.empty()) {
        throw std::invalid_argument("Formula is empty");
    }
    Formula = formula;
    Postfix.clear();
}
std::string TPostfix::GetFormula() const {
    return Formula;
}
std::string TPostfix::GetPostfix() const {
    return Postfix;
}
void TPostfix::CheckFormula() const {
    if (Formula.empty()) { 
        throw FormulaException("Formula is empty", 0); 
    }
    TStack<char> brackets(Formula.length());
    bool needOperand = true;
    for (int i = 0; i < Formula.length(); i++) {
        char ch = Formula[i];
        if (isspace(ch)) {
            continue;
        }
        if (isdigit(ch) || ch == '.') {
            if (!needOperand) { 
                throw FormulaException("Missing operator", i); 
            }
            int dots = 0;
            bool hasDigit = false;
            while (i < Formula.length() && (isdigit(Formula[i]) || Formula[i] == '.')) {
                if (Formula[i] == '.') {
                    dots++;
                }
                else {
                    hasDigit = true;
                }

                if (dots > 1) { 
                    throw FormulaException("Wrong number", i); 
                }
                i++;
            }
            if (!hasDigit) { 
                throw FormulaException("Wrong number", i);
            }
            i--;
            needOperand = false;
            continue;
        }
        if (isalpha(ch)) {
            if (!needOperand) {
                throw FormulaException("Missing operator", i);
            }
            std::string name;
            while (i < Formula.length() && isalpha(Formula[i])) {
                name += Formula[i];
                i++;
            }
            i--;
            if (IsFunction(name)) {
                int next = i + 1;
                while (next < Formula.length() && isspace(Formula[next])) {
                    next++;
                }
                if (next >= Formula.length() || Formula[next] != '(') {
                    throw FormulaException("Function needs brackets", i);
                }
                needOperand = true;
            }
            else {
                if (!needOperand) {
                    throw FormulaException("Missing operator", i);
                }
                needOperand = false;
            }
            continue;
        }
        if (ch == '(') {
            if (!needOperand) { 
                throw FormulaException("Missing operator", i); 
            }
            brackets.Push(ch);
            needOperand = true;
            continue;
        }
        if (ch == ')') {
            if (brackets.IsEmpty()) {
                throw FormulaException("Extra closing bracket", i); 
            }
            if (needOperand) {
                throw FormulaException("Empty brackets", i);
            }
            brackets.Pop();
            needOperand = false;
            continue;
        }
        if (!IsOperator(ch)) {
            throw FormulaException("Unknown symbol", i);
        }
        if (ch == '-' && needOperand) {
            continue;
        }
        if (needOperand) { 
            throw FormulaException("Operator without operand", i); 
        }
        needOperand = true;
        int next = i + 1;
        while (next < Formula.length() && isspace(Formula[next])) {
            next++;
        }
        if (next < Formula.length() && IsOperator(Formula[next]) && Formula[next] != '-') {
            throw FormulaException("Two operators", i);
        }
    }
    if (!brackets.IsEmpty()) { 
        throw FormulaException("Missing closing bracket", Formula.length() - 1);
    }
    if (needOperand) { 
        throw FormulaException("Expression ends with operator", Formula.length() - 1); 
    }
}
void TPostfix::ToPostfix() {
    CheckFormula();
    Postfix.clear();
    TStack<std::string> stack(Formula.length());
    for (int i = 0; i < Formula.length(); i++) {
        char ch = Formula[i];
        if (isspace(ch)) {
            continue;
        }
        if (isdigit(ch) || ch == '.') {
            std::string number;
            while (i < Formula.length() && (isdigit(Formula[i]) || Formula[i] == '.')) {
                number += Formula[i];
                i++;
            }
            i--;
            Postfix += number + " ";
            continue;
        }
        if (isalpha(ch)) {
            std::string name;
            while (i < Formula.length() && isalpha(Formula[i])) {
                name += Formula[i];
                i++;
            }
            i--;
            if (IsFunction(name)) {
                stack.Push(name);
            }
            else {
                Postfix += name + " ";
            }
            continue;
        }
        if (ch == '(') {
            stack.Push("(");
            continue;
        }
        if (ch == ')') {
            while (!stack.IsEmpty() && stack.GetTop() != "(") {
                Postfix += stack.Pop() + " ";
            }
            if (stack.IsEmpty()) { 
                throw FormulaException("Extra closing bracket", i);
            }
            stack.Pop();
            if (!stack.IsEmpty() && IsFunction(stack.GetTop())) {
                Postfix += stack.Pop() + " ";
            }
            continue;
        }
        if (IsOperator(ch)) {
            bool unary = false;
            if (ch == '-') {
                int prev = i - 1;
                while (prev >= 0 && isspace(Formula[prev])) {
                    prev--;
                }
                if (prev < 0 || Formula[prev] == '(' || IsOperator(Formula[prev])) {
                    unary = true;
                }
            }
            if (unary) {
                stack.Push("~");
                continue;
            }
            while (!stack.IsEmpty() && stack.GetTop() != "(" &&
                Priority(stack.GetTop()[0]) >= Priority(ch)) {
                Postfix += stack.Pop() + " ";
            }
            stack.Push(std::string(1, ch));
        }
    }
    while (!stack.IsEmpty()) {
        if (stack.GetTop() == "(") { 
            throw FormulaException("Missing closing bracket", Formula.length() - 1);
        }
        Postfix += stack.Pop() + " ";
    }
    if (!Postfix.empty()) {
        Postfix.pop_back();
    }
}
double TPostfix::Calculate(std::istream& input, std::ostream& output) const {
    if (Postfix.empty()) {
        throw std::runtime_error("Postfix is empty");
    }
    TStack<double> values(Postfix.length());
    TStack<Variable> variables(100);
    std::string item;
    for (int i = 0; i < Postfix.length(); i++) {
        if (Postfix[i] == ' ') {
            continue;
        }
        item.clear();
        while (i < Postfix.length() && Postfix[i] != ' ') {
            item += Postfix[i];
            i++;
        }
        if (item == "+") {
            double b = values.Pop();
            double a = values.Pop();
            values.Push(a + b);
            continue;
        }
        if (item == "-") {
            double b = values.Pop();
            double a = values.Pop();
            values.Push(a - b);
            continue;
        }
        if (item == "*") {
            double b = values.Pop();
            double a = values.Pop();
            values.Push(a * b);
            continue;
        }
        if (item == "/") {
            double b = values.Pop();
            double a = values.Pop();
            if (b == 0) { 
                throw std::runtime_error("Division by zero");
            }
            values.Push(a / b);
            continue;
        }
        if (item == "~") {
            values.Push(-values.Pop());
            continue;
        }
        if (item == "cos") {
            values.Push(cos(values.Pop()));
            continue;
        }
        bool isNumber = true;
        bool hasDigit = false;
        for (int i = 0; i < item.length(); i++) {
            if (isdigit(item[i])) {
                hasDigit = true;
            }
            if (!isdigit(item[i]) && item[i] != '.') {
                isNumber = false;
                break;
            }
        }
        if (isNumber && hasDigit) {
            values.Push(std::stod(item));
            continue;
        }
        double value = 0;
        bool found = false;
        for (int i = 0; i < variables.GetSize(); i++) {
            if (variables.Get(i).name == item) {
                value = variables.Get(i).value;
                found = true;
                break;
            }
        }
        if (!found) {
            output << item << " = ";
            if (!(input >> value)) {
                throw std::runtime_error("Wrong variable value");
            }
            Variable variable;
            variable.name = item;
            variable.value = value;
            variables.Push(variable);
        }
        values.Push(value);
    }
    return values.Pop();
}