#pragma once
#include <string>
#include <vector>
#include <map>
#include <stdexcept>

class TPostfix {
private:
    std::string infix;
    std::string postfix;
    std::map<std::string, double> variables;

    bool IsOperator(char c) const;
    int GetPriority(char op) const;
    bool IsVariableStart(char c) const;
    bool IsVariableChar(char c) const;

public:
    TPostfix(const std::string& expr);

    std::string GetInfix() const { return infix; }
    std::string GetPostfix() const { return postfix; }

    void ToPostfix();

    double Calculate();

    void SetVariable(const std::string& name, double value);

    void ClearVariables();
};