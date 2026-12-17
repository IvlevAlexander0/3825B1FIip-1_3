#pragma once
#include "TPostfix.h"
#include <stdexcept>
#include <iostream>
#include <cctype>
#include <string>
#include <cmath>

// Поиск переменной по имени среди уже введённых значений.
const TPostfix::TVariable* TPostfix::FindVariable(const std::string& name) const {
    for (const TVariable& var : variables) {
        if (var.name == name) {
            return &var;
        }
    }
    return nullptr;
}

void TPostfix::Tokenize() {
    lexemes.clear();
    const int n = static_cast<int>(infix.size());
    int i = 0;
    while (i < n) {
        unsigned char uc = static_cast<unsigned char>(infix[i]);

        if (std::isspace(uc)) {
            ++i;
            continue;
        }

        // Число: цифры и не более одной точки
        if (std::isdigit(uc) || (infix[i] == '.' && i + 1 < n && std::isdigit(static_cast<unsigned char>(infix[i + 1])))) {
            int start = i;
            int dots = 0;
            while (i < n) {
                unsigned char c = static_cast<unsigned char>(infix[i]);
                if (std::isdigit(c)) {
                    ++i;
                }
                else if (infix[i] == '.') {
                    ++dots;
                    ++i;
                }
                else {
                    break;
                }
            }

            std::string text = infix.substr(start, i - start);
            double value = 0.0;
            if (dots > 1) {
                errors.push_back({ "Incorrect number: several dots", start + 1 });
            }
            else {
                try {
                    value = std::stod(text);
                }
                catch (const std::exception&) {
                    errors.push_back({ "Invalid number", start + 1 });
                }
            }

            lexemes.push_back({ text, LNUM, value, start + 1 });
            continue;
        }

        // Идентификатор: переменная или функция exp
        if (std::isalpha(uc) || infix[i] == '_') {
            int start = i;

            while (i < n) {
                unsigned char c = static_cast<unsigned char>(infix[i]);
                if (std::isalnum(c) || infix[i] == '_') {
                    ++i;
                }
                else {
                    break;
                }
            }

            std::string name = infix.substr(start, i - start);

            if (name == "exp") {
                lexemes.push_back({ name, LFUNC, 0.0, start + 1 });
            }
            else {
                lexemes.push_back({ name, LVAR, 0.0, start + 1 });
            }
            continue;
        }

        // Бинарные операции, кроме минуса
        if (infix[i] == '+' || infix[i] == '*' || infix[i] == '/') {
            lexemes.push_back({ std::string(1, infix[i]), LOPER, 0.0, i + 1 });
            ++i;
            continue;
        }

        // Минус: унарный или бинарный
        if (infix[i] == '-') {
            bool unary = lexemes.empty() || lexemes.back().type == LOPER || lexemes.back().type == LLBR || lexemes.back().type == LUMIN || lexemes.back().type == LFUNC;
            lexemes.push_back({ "-", unary ? LUMIN : LOPER, 0.0, i + 1 });
            ++i;
            continue;
        }

        if (infix[i] == '(') {
            lexemes.push_back({ "(", LLBR, 0.0, i + 1 });
            ++i;
            continue;
        }

        if (infix[i] == ')') {
            lexemes.push_back({ ")", LRBR, 0.0, i + 1 });
            ++i;
            continue;
        }

        errors.push_back({ std::string("Invalid character '") + infix[i] + "'", i + 1 });
        ++i;
    }
}

int TPostfix::Priority(const TLexeme& lex) const {
    switch (lex.type) {
    case LLBR:
    case LRBR:
        return 0;

    case LOPER:
        if (lex.text == "+" || lex.text == "-") return 1;
        if (lex.text == "*" || lex.text == "/") return 2;
        throw std::logic_error("Unknown binary operator: " + lex.text);

    case LUMIN:
        return 3;

    case LNUM:
    case LVAR:
        throw std::logic_error("Priority is not defined for operand: " + lex.text);
    }
    throw std::logic_error("Unknown lexeme type");
}

std::string TPostfix::GetPostfix() const {
    std::string res;
    for (size_t i = 0; i < postfix.size(); ++i) {
        if (i > 0) {
            res += ' ';
        }
        res += postfix[i].text;
    }
    return res;
}

std::string TPostfix::GetErrorsText() const {
    std::string res;
    for (size_t i = 0; i < errors.size(); ++i) {
        if (i > 0) {
            res += '\n';
        }
        res += "Position " + std::to_string(errors[i].pos) + ": " + errors[i].message;
    }
    return res;
}

double TPostfix::ApplyOperation(char op, double a, double b) const {
    switch (op) {
    case '+':
        return a + b;

    case '-':
        return a - b;

    case '*':
        return a * b;

    case '/':
        if (b == 0.0) {
            throw std::runtime_error("Division by zero");
        }
        return a / b;

    default:
        throw std::runtime_error(std::string("Unknown operation: ") + op);
    }
}

void TPostfix::InputVariables(std::istream& in, std::ostream& out) {
    for (const TLexeme& lex : lexemes) {
        if (lex.type != LVAR) {
            continue;
        }

        if (FindVariable(lex.text) != nullptr) {
            continue;
        }

        double value = 0.0;
        out << "Input variable's value " << lex.text << ": ";

        if (!(in >> value)) {
            throw std::runtime_error("Incorrect input of variable's value " + lex.text);
        }

        variables.push_back({ lex.text, value });
    }
}

bool TPostfix::Validate() {
    if (lexemes.empty()) {
        errors.push_back({ "Empty string", 1 });
        return false;
    }

    bool expectOperand = true;
    TStack<int> bracketPos;

    for (size_t i = 0; i < lexemes.size(); ++i) {
        const TLexeme& lex = lexemes[i];

        switch (lex.type) {
        case LNUM:
        case LVAR:
            if (!expectOperand) {
                errors.push_back({ "Operation expected", lex.pos });
                return false;
            }
            expectOperand = false;
            break;

        case LUMIN:
            if (!expectOperand) {
                errors.push_back({ "Unary minus in an unacceptable location", lex.pos });
                return false;
            }
            break;

        case LFUNC:
            if (!expectOperand) {
                errors.push_back({ "Function in an invalid location", lex.pos });
                return false;
            }

            if (i + 1 >= lexemes.size() || lexemes[i + 1].type != LLBR) {
                errors.push_back({ "An opening bracket was expected after the function", lex.pos });
                return false;
            }
            break;

        case LLBR:
            if (!expectOperand) {
                errors.push_back({ "An operand was expected before '('", lex.pos });
                return false;
            }

            bracketPos.Push(lex.pos);
            expectOperand = true;
            break;

        case LRBR:
            if (expectOperand) {
                errors.push_back({ "An operand was expected before ')'", lex.pos });
                return false;
            }

            if (bracketPos.IsEmpty()) {
                errors.push_back({ "An extra closing parenthesis", lex.pos });
                return false;
            }

            bracketPos.Pop();
            expectOperand = false;
            break;

        case LOPER:
            if (expectOperand) {
                errors.push_back({ "An operand was expected before the operation", lex.pos });
                return false;
            }

            expectOperand = true;
            break;
        }
    }

    if (expectOperand) {
        errors.push_back({ "An operand was expected at the end of the expression",
                          static_cast<int>(infix.size()) + 1 });
        return false;
    }

    if (!bracketPos.IsEmpty()) {
        errors.push_back({ "The closing parenthesis is missing", bracketPos.Top() });
        return false;
    }

    return true;
}

bool TPostfix::ToPostfix() {
    lexemes.clear();
    postfix.clear();
    errors.clear();
    Tokenize();

    if (!errors.empty()) {
        return false;
    }

    if (!Validate()) {
        return false;
    }

    TStack<TLexeme> opStack;

    for (const TLexeme& lex : lexemes) {
        if (lex.type == LNUM || lex.type == LVAR) {
            postfix.push_back(lex);
        }
        else if (lex.type == LFUNC) {
            opStack.Push(lex);
        }
        else if (lex.type == LLBR) {
            opStack.Push(lex);
        }
        else if (lex.type == LRBR) {
            bool found_left_bracket = false;

            while (!opStack.IsEmpty()) {
                TLexeme top = opStack.Pop();

                if (top.type == LLBR) {
                    found_left_bracket = true;
                    break;
                }

                postfix.push_back(top);
            }

            if (!opStack.IsEmpty() && opStack.Top().type == LFUNC) {
                postfix.push_back(opStack.Pop());
            }
        }
        else if (lex.type == LOPER || lex.type == LUMIN) {
            int currentPriority = Priority(lex);
            bool rightAssociative = (lex.type == LUMIN);

            while (!opStack.IsEmpty() && opStack.Top().type != LLBR) {
                int topPriority = Priority(opStack.Top());

                if (topPriority > currentPriority ||
                    (!rightAssociative && topPriority == currentPriority)) {
                    postfix.push_back(opStack.Pop());
                }
                else {
                    break;
                }
            }

            opStack.Push(lex);
        }
    }

    while (!opStack.IsEmpty()) {
        TLexeme top = opStack.Pop();

        if (top.type == LLBR) {
            errors.push_back({ "The closing parenthesis is missing", top.pos });
            return false;
        }

        postfix.push_back(top);
    }

    if (postfix.empty()) {
        errors.push_back({ "Empty string", 1 });
        return false;
    }

    return true;
}

double TPostfix::Calculate(std::istream& in, std::ostream& out, bool reread_variables) {
    if (postfix.empty()) {
        if (!ToPostfix()) {
            throw std::runtime_error(GetErrorsText());
        }
    }
    if (reread_variables) {
        variables.clear();
    }
    InputVariables(in, out);
    TStack<double> st;

    for (const TLexeme& lex : postfix) {
        switch (lex.type) {
        case LNUM:
            st.Push(lex.value);
            break;

        case LVAR: {
            const TVariable* var = FindVariable(lex.text);
            if (var == nullptr) {
                throw std::runtime_error("No value for variable " + lex.text);
            }
            st.Push(var->value);
            break;
        }
        case LUMIN: {
            if (st.IsEmpty()) {
                throw std::runtime_error("Insufficient operands for the unary minus");
            }

            double a = st.Pop();
            st.Push(-a);
            break;
        }

        case LOPER: {
            if (st.Size() < 2) {
                throw std::runtime_error("There are not enough operands for the operation " + lex.text);
            }

            double b = st.Pop();
            double a = st.Pop();
            st.Push(ApplyOperation(lex.text[0], a, b));
            break;
        }

        case LFUNC: {
            if (st.IsEmpty()) {
                throw std::runtime_error("Insufficient operands for the function " + lex.text);
            }

            double a = st.Pop();

            if (lex.text == "exp") {
                st.Push(std::exp(a));
            }
            else {
                throw std::runtime_error("Unknown function: " + lex.text);
            }
            break;
        }

        default:
            throw std::runtime_error("Incorrect lexeme in postfix notation");
        }
    }

    if (st.Size() != 1) {
        throw std::runtime_error("Incorrect expression");
    }

    return st.Pop();
}
