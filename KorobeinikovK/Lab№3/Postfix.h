#pragma once
#include <stdexcept>
#include <string>
#include <vector>
#include <cmath>
#include <iostream>

template<typename T>
class TStack {
private:
	T* mem;
	size_t Size;
	size_t topInd;

	void resize() {
		size_t NSize = Size + Size / 2u;
		if (NSize <= Size) {
			NSize = Size + 1u;
		}
		T* Nmem = new T[NSize]();
		for (size_t i = 0; i < topInd; ++i) {
			Nmem[i] = mem[i];
		}
		delete[] mem;
		mem = Nmem;
		Size = NSize;
	}
public:
	TStack(size_t sz = 40): Size(sz), topInd(0) {
		if (Size > 0) {
			mem = new T[Size]();
		}
		else {
			mem = nullptr;
		}
	}
	TStack(const TStack& st): Size(st.Size), topInd(st.topInd) {
		if (Size > 0) {
			mem = new T[Size]();
			for (size_t i = 0; i < topInd; ++i) {
				mem[i] = st.mem[i];
			}
		}
		else {
			mem = nullptr;
		}
	}
	~TStack() {
		delete[] mem;
	}
	TStack& operator=(const TStack& st) {
		if (this != &st) {
			T* Nmem = nullptr;
			if (st.Size > 0) {
				Nmem = new T[st.Size]();
				for (size_t i = 0; i < st.topInd; ++i) {
					Nmem[i] = st.mem[i];
				}
			}
			delete[] mem;
			mem = Nmem;
			Size = st.Size;
			topInd = st.topInd;
		}
		return *this;
	}
	void Push(const T& val) {
		if (topInd >= Size) {
			resize();
		}
		mem[topInd++] = val;
	}
	T& Top() { 
		if (Empty()) {
			throw std::out_of_range("Stack is empty!");
		}
		return mem[topInd - 1]; 
	}
	void Pop() {
		if (Empty()) {
			throw std::out_of_range("Stack is empty!");
		}
		topInd--;
	}
	bool Empty() const { return topInd == 0; }
	size_t GetElemCount() const { return topInd; }
	size_t GetSize() const { return Size; }
};

enum class LexemType { Const, Var, Op, Func, SpecCh};
struct Lexem {
	LexemType type;
	std::string val;
	double num;
	size_t priority;
	bool isInit;
	Lexem(): type(LexemType::Const), val(""), num(0.0), priority(0), isInit(true) {}
	Lexem(LexemType l,std::string str, double n = 0.0, size_t pr = 0): type(l), val(str), num(n), priority(pr), 
		isInit(false) {}
};

class TPostfix {
private:
	std::string infix;
	std::vector<Lexem> lexems;
	std::vector<Lexem> postfix;
public:
	TPostfix(const std::string& inf) : infix(inf) {}
	void Parse() {
		lexems.clear();
		size_t i = 0;
		bool Operand = true;
		while (i < infix.length()) {
			char ch = infix[i];
			if (ch == ' ' || ch == '\n' || ch == '\t') {
				i++;
				continue;
			}
			if ((ch >= '0' && ch <= '9') || ch == '.') {
				if (!Operand) {
					throw std::invalid_argument("Missing operator before number! Index: " + std::to_string(i));
				}
				double val = 0.0;
				std::string NumStr = "";
				bool hasDot = false;
				double MultFraction = 0.1;
				while (i < infix.length() && ((infix[i] >= '0' && infix[i] <= '9') || infix[i] == '.')) {
					if (infix[i] == '.') {
						if (hasDot) {
							throw std::invalid_argument("Two dots by a number! Index: " + std::to_string(i));
						}
						hasDot = true;
						NumStr += infix[i];
						i++;
					}
					else {
						NumStr += infix[i];
						int dig = infix[i] - '0';
						if (!hasDot) {
							val = val * 10.0 + dig;
						}
						else {
							val += dig * MultFraction;
							MultFraction *= 0.1;
						}
						i++;
					}
				}
				if (NumStr == "." || NumStr.front() == '.' || NumStr.back() == '.') {
					throw std::invalid_argument("Invalid number format! Index: " + std::to_string(i));
				}
				if (i < infix.length() && ((infix[i] >= 'a' && infix[i] <= 'z') || (infix[i] >= 'A' && infix[i] <= 'Z'))) {
					throw std::invalid_argument("constant in front of a variable! Index: " + std::to_string(i));
				}
				lexems.push_back(Lexem(LexemType::Const, NumStr, val));
				Operand = false;
				continue;
			}
			else if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
				if (!Operand) {
					throw std::invalid_argument("Missing operator before variable! Index: " + std::to_string(i));
				}
				std::string var = "";
				while (i < infix.length() && ((infix[i] >= 'a' && infix[i] <= 'z') || (infix[i] >= 'A' && infix[i] <= 'Z'))) {
					var += infix[i];
					i++;
				}
				std::string func = var;
				for (size_t j = 0; j < func.length(); ++j) {
					if (func[j] >= 'A' && func[j] <= 'Z') {
						func[j] = func[j] - 'A' + 'a';
					}
				}
				if (func == "cos") {
					lexems.push_back(Lexem(LexemType::Func, func, 0.0, 4));
					size_t j = i;
					while (j < infix.length() && (infix[j] == ' ' || infix[j] == '\t')) {
						j++;
					}
					if (j >= infix.length() || infix[j] != '(') {
						throw std::invalid_argument("Function 'cos' must be followed by '(' at index: " + std::to_string(i));
					}
				}
				else {
					lexems.push_back(Lexem(LexemType::Var, var));
					Operand = false;
				}
				if (i < infix.length() && ((infix[i] >= '0' && infix[i] <= '9'))) {
					throw std::invalid_argument("constant after a variable! Index: " + std::to_string(i));
				}
				continue;
			}
			else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
				size_t priority = 0;
				if (ch == '+' || ch == '-') {
					priority = 1;
				}
				else {
					priority = 2;
				}
				if (ch == '-') {
					bool isUnary = false;
					if (Operand) {
						isUnary = true;
					}
					if (isUnary) {
						lexems.push_back(Lexem(LexemType::Op, "~", 0.0, 3));
						i++;
						continue;
					}
				}
				if (Operand) {
					throw std::invalid_argument("Unknown operator! Index: " + std::to_string(i));
				}
				if (!lexems.empty() && lexems.back().type == LexemType::Op) {
					throw std::invalid_argument("Two operators in a row! Index: " + std::to_string(i));
				}
				lexems.push_back(Lexem(LexemType::Op, std::string(1, ch), 0.0, priority));
				Operand = true;
				i++;
				continue;
			}
			else if (ch == '(' || ch == ')') {
				if (ch == '(') {
					if (!Operand) {
						throw std::invalid_argument("Missing operator before '(' at index: " + std::to_string(i));
					}
					if (!lexems.empty()) {
						if (lexems.back().type == LexemType::Const || lexems.back().type == LexemType::Var ||
							(lexems.back().type == LexemType::SpecCh && lexems.back().val == ")")) {
							throw std::invalid_argument("Missing operator before '(' at index: " + std::to_string(i));
						}
					}
					lexems.push_back(Lexem(LexemType::SpecCh, "("));
				}
				else {
					if (Operand) {
						throw std::invalid_argument("Empty brackets or missing operand before ')' at index: " + std::to_string(i));
					}
					lexems.push_back(Lexem(LexemType::SpecCh, ")"));
					Operand = false;
				}
				i++;
				continue;
			}

			else {
				throw std::invalid_argument("Unknown character - '" + std::string(1, ch) + "'! Index: " + std::to_string(i));
			}
		}
		if (Operand && !lexems.empty()) {
			throw std::invalid_argument("Expression ends with operator or incomplete expression");
		}
		if (lexems.empty()) {
			throw std::invalid_argument("Empty expression");
		}
	}
	void RevPolish() {
		postfix.clear();
		TStack<Lexem> stack;
		for (size_t i = 0; i < lexems.size(); ++i) {
			Lexem cur = lexems[i];
			if (cur.type == LexemType::Const || cur.type == LexemType::Var) {
				postfix.push_back(cur);
			}
			else if (cur.type == LexemType::Func) {
				stack.Push(cur);
			}
			else if (cur.type == LexemType::SpecCh && cur.val == "(") {
				stack.Push(cur);
			}
			else if (cur.type == LexemType::SpecCh && cur.val == ")") {
				while (!stack.Empty() && stack.Top().val != "(") {
					postfix.push_back(stack.Top());
					stack.Pop();
				}
				if (!stack.Empty()) {
					stack.Pop();
				}
				else {
					throw std::invalid_argument("Missing opening parenthesis!");
				}
			}
			else if (cur.type == LexemType::Op) {
				while (!stack.Empty() && stack.Top().val != "(" && (stack.Top().priority >= cur.priority)) {
					postfix.push_back(stack.Top());
					stack.Pop();
				}
				stack.Push(cur);
			}
		}
		while (!stack.Empty()) {
			if (stack.Top().val == "(") {
				throw std::invalid_argument("An opening parenthesis remains!");
			}
			postfix.push_back(stack.Top());
			stack.Pop();
		}
	}
	double Calculate() {
		TStack<double> stack;
		for (size_t i = 0; i < postfix.size(); ++i) {
			Lexem cur = postfix[i];
			if (cur.type == LexemType::Const) {
				stack.Push(cur.num);
			}
			else if (cur.type == LexemType::Var) {
				if (!cur.isInit) {
					std::cout << "Enter value for " << cur.val << ": ";
					if (!(std::cin >> cur.num)) {
						std::cin.clear();
						std::cin.ignore(1000, '\n');
						throw std::invalid_argument("Invalid input for variable: " + cur.val);
					}
					cur.isInit = true;
					for (size_t j = 0; j < postfix.size(); ++j) {
						if (postfix[j].type == LexemType::Var && postfix[j].val == cur.val) {
						postfix[j].num = cur.num;
						postfix[j].isInit = true;
						}
					}
				}
				stack.Push(cur.num);
			}
			else if (cur.type == LexemType::Func) {
				if (stack.Empty()) {
					throw std::invalid_argument("Not enough operands for " + cur.val);
				}
				double x = stack.Top();
				stack.Pop();
				if (cur.val == "cos") {
					stack.Push(std::cos(x));
				}
			}
			else if (cur.type == LexemType::Op) {
				if (cur.val == "~") {
					if (stack.Empty()) {
						throw std::invalid_argument("Not enough operands for unary minus");
					}
					double x = stack.Top();
					stack.Pop();
					stack.Push(-x);
				}
				else {
					if (stack.GetElemCount() < 2) {
						throw std::invalid_argument("Not enough operands for operator - " + cur.val);
					}
					double b = stack.Top();
					stack.Pop();
					double a = stack.Top();
					stack.Pop();
					char op = cur.val[0];
					switch (op) {
					case '+':
						stack.Push(a + b);
						break;
					case '-':
						stack.Push(a - b);
						break;
					case '*':
						stack.Push(a * b);
						break;
					case '/':
						if (b == 0.0) {
							throw std::invalid_argument("Division by zero!");
						}
						stack.Push(a / b);
						break;
					}
				}
			}
		}
		if (stack.Empty()) {
			throw std::invalid_argument("Invalid expression!");
		}
		return stack.Top();
	}
	std::string GetPostfix() const {
		std::string revPolish = "";
		for (size_t i = 0; i < postfix.size(); ++i) {
			if (i > 0) {
				revPolish += " ";
			}
			revPolish += postfix[i].val;
		}
		return revPolish;
	}
	std::string GetInfix() const { return infix; }
	const std::vector<Lexem>& GetLexems() const { return lexems; }
};