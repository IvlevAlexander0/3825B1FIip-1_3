#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>
#include "Stack.h"

class TPostfix {
private:
	std::vector<std::string> post;
	std::vector<std::string> varnames;
	std::string infix;
	std::string postfix;

	bool isdigit(char c) const {
		return (c >= '0' && c <= '9');
	}

	bool isletter(char c) const {
		return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
	}

	int priority(const std::string& op) const {
		if (op == "(")
			return 0;
		if (op == "+" || op == "-") 
			return 1;
		if (op == "*" || op == "/") 
			return 2;
		if (op == "~" || op == "ln") 
			return 3;
		return -1;
	}

	void ToPostfix() {
		postfix.clear();
		post.clear();
		varnames.clear();

		TStack<std::string> ops;
		TStack<size_t> bracketpos;

		bool expectoperand = true;

		size_t i = 0;
		while (i < infix.size()) {
			char c = infix[i];

			if (c == ' ' || c == '\t') {
				i++;
				continue;
			}

			if (isdigit(c) || c == '.') {
				if (!expectoperand) {
					throw std::invalid_argument("Missing operator before number at index " + std::to_string(i));
				}

				std::string num;
				int dots = 0;
				size_t start = i;
				while (i < infix.size() && (isdigit(infix[i]) || infix[i] == '.')) {
					if (infix[i] == '.')
						dots++;
					if (dots > 1)
						throw std::invalid_argument("Number format error (multiple dots) at index " + std::to_string(i));
					num += infix[i];
					i++;
				}
				if (num.front() == '.' || num.back() == '.')
					throw std::invalid_argument("Number format error (invalid dot placement) at index " + std::to_string(start));
				post.push_back(num);
				expectoperand = false;
				continue;
			}

			if (isletter(c)) {
				if (!expectoperand)
					throw std::invalid_argument("Missing operator before number at index " + std::to_string(i));

				std::string word;
				while (i < infix.size() && (isletter(infix[i]) || isdigit(infix[i]))) {
					word += infix[i];
					i++;
				}

				if (word == "ln") {
					while (i < infix.size() && (infix[i] == ' ' || infix[i] == '\t')) 
						i++;
					if (i >= infix.size() || infix[i] != '(')
						throw std::invalid_argument("Expect (" + std::to_string(i));
					ops.push("ln");
				}
				else {
					post.push_back(word);
					bool found = false;
					for (size_t k = 0; k < varnames.size(); ++k)
						if (varnames[k] == word) {
							found = true;
						}
					if (!found) {
						varnames.push_back(word);
					}
					expectoperand = false;
				}
				continue;
			}

			if (c == '(') {
				if (!expectoperand)
					throw std::invalid_argument("Missing operator before '(' at index " + std::to_string(i));
				ops.push("(");
				bracketpos.push(i);
				i++;
				continue;
			}

			if (c == ')') {
				if (expectoperand)
					throw std::invalid_argument("Empty brackets or missing operand before ')' at index " + std::to_string(i));
				if (bracketpos.empty())
					throw std::invalid_argument("Bracket error (unmatched closing ')') at index " + std::to_string(i));
				bracketpos.pop();
				while (!ops.empty() && ops.top() != "(") {
					post.push_back(ops.top());
					ops.pop();
				}
				ops.pop();

				if (!ops.empty() && ops.top() == "ln") {
					post.push_back("ln");
					ops.pop();
				}
				i++;
				continue;
			}

			if (c == '+' || c == '-' || c == '*' || c == '/') {
				if (expectoperand) {
					if (c == '-') {
						ops.push("~");
						i++;
						continue;
					}
					throw std::invalid_argument("Unexpected binary operator at index " + std::to_string(i));
				}

				std::string op(1, c);
				while (!ops.empty() && priority(ops.top()) >= priority(op)) {
					post.push_back(ops.top());
					ops.pop();
				}
				ops.push(op);
				expectoperand = true;
				i++;
				continue;
			}
			throw std::invalid_argument("Invalid character '" + std::string(1, c) + "' at index " + std::to_string(i));
		}

		if (post.empty() && ops.empty())
			throw std::invalid_argument("Empty expression");
		if (!bracketpos.empty())
			throw std::invalid_argument("Unclosed opening '(' at index " + std::to_string(bracketpos.top()));
		if (expectoperand)
			throw std::invalid_argument("Operand at the end");

		while (!ops.empty()) {
			post.push_back(ops.top());
			ops.pop();
		}

		for (size_t i = 0; i < post.size(); ++i) {
			if (i > 0) 
				postfix += " ";
			postfix += post[i];
		}
	}

public:
	TPostfix() = default;

	TPostfix(const std::string& ex) : infix(ex) {
		ToPostfix();
	}

	std::string getInfix() const {
		return infix;
	}

	std::string getPostfix() const {
		return postfix;
	}

	double calculate(const std::vector<std::string>& names, const std::vector<double>& values) const {
		if (post.empty()) {
			throw std::invalid_argument("Expression is not set");
		}
		if (names.size() != values.size()) {
			throw std::invalid_argument("Count of variable names and values must match");
		}

		TStack<double> st;

		for (size_t i = 0; i < post.size(); ++i) {
			const std::string& t = post[i];
			if (isdigit(t[0])) {
				st.push(std::stod(t));
			}
			else if (isletter(t[0]) && t != "ln") {
				bool found = false;
				for (size_t k = 0; k < names.size(); ++k) {
					if (names[k] == t) {
						st.push(values[k]);
						found = true;
						break;
					}
				}
				if (!found)
					throw std::invalid_argument("Variable value not provided: " + t);
			}
			else if (t == "~") {
				double a = st.top();
				st.pop();
				st.push(-a);
			}
			else if (t == "ln") {
				double a = st.top();
				st.pop();
				if (a <= 0)
					throw std::invalid_argument("Argument of ln must be > 0");
				st.push(std::log(a));
			}
			else {
				double b = st.top();
				st.pop();
				double a = st.top();
				st.pop();
				if (t == "+")
					st.push(a + b);
				else if (t == "-")
					st.push(a - b);
				else if (t == "*")
					st.push(a * b);
				else if (t == "/") {
					if (b == 0)
						throw std::invalid_argument("Division by zero");
					st.push(a / b);
				}
			}
		}
		return st.top();
	}
	double calculate() const {
		if (post.empty()) {
			throw std::invalid_argument("Expression is not set");
		}
		std::vector<double> values(varnames.size());
		for (size_t i = 0; i < varnames.size(); ++i) {
			std::cout << "Enter value for " << varnames[i] << ": ";
			if (!(std::cin >> values[i])) {
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				throw std::invalid_argument("Invalid number entered for variable " + varnames[i]);
			}
		}
		return calculate(varnames, values);
	}
};