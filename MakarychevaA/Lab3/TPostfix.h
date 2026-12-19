#pragma once
#include <string>
#include <vector>
#include <map>
#include <stdexcept>

class TPostfix {
public:
    explicit TPostfix(const std::string& expr);

    std::string GetInfix() const { return infix_; }

    std::string GetPostfix() const { return postfix_; }

    void Validate() const;

    double Calculate();

    double Calculate(const std::map<std::string, double>& values);

    std::vector<std::string> GetVariables() const;

private:
    std::string infix_;
    std::string postfix_;
    std::vector<std::string> variables_;

    void ToPostfix();
    bool IsOperator(char c) const;
    bool IsFunction(const std::string& s) const;
    int  Priority(char op) const;

    static bool IsDigit(char c) { return c >= '0' && c <= '9'; }
    static bool IsLetter(char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    }
};
