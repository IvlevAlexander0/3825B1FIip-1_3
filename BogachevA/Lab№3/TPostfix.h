#pragma once
#include <string>
#include <stdexcept>
#include <iostream>
#include "TStack.h"
class FormulaException : public std::exception {
private:
    std::string message;
    int position;
public:
    FormulaException(const std::string& msg, int pos) {
        message = msg;
        position = pos;
    }
    const char* what() const noexcept override {
        return message.c_str();
    }
    int GetPosition() const {
        return position;
    }
};
class TPostfix {
private:
    std::string Formula;
    std::string Postfix;
    bool IsOperator(char ch) const;
    bool IsFunction(const std::string& str) const;
    int Priority(char op) const;
public:
    TPostfix();
    TPostfix(const std::string& formula);
    void SetFormula(const std::string& formula);
    std::string GetFormula() const;
    std::string GetPostfix() const;
    void CheckFormula() const;
    void ToPostfix();
    double Calculate(std::istream& input, std::ostream& output) const;
};
struct Variable {
    std::string name;
    double value;
    bool operator!=(const Variable& other) const {
        return name != other.name || value != other.value;
    }
};