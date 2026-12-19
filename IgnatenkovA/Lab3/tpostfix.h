#pragma once
#include <iostream>
#include <string>

class TPostfix {
    std::string infix;
    std::string postfix;

    std::string ReadNumber(int& pos) const;
    std::string ReadName(int& pos) const;
    void ToPostfix();

public:
    explicit TPostfix(const std::string& expression);
    const std::string& GetInfix() const;
    const std::string& GetPostfix() const;
    double Calculate(std::istream& input = std::cin, std::ostream& output = std::cout) const;
};
