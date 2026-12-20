#include "tpostfix.h"
#include "tstack.h"
#include <cctype>
#include <cmath>
#include <map>
#include <sstream>

using namespace std;

struct Operation {
    char sign;
    int pos;
};

static int Priority(char sign) {
    if (sign == '~') return 3;
    if (sign == '*' || sign == '/') return 2;
    if (sign == '+' || sign == '-') return 1;
    return 0;
}

static void Error(const string& message, int pos) {
    throw invalid_argument(message + ", позиция " + to_string(pos + 1));
}

TPostfix::TPostfix(const string& expression) : infix(expression) {
    ToPostfix();
}

const string& TPostfix::GetInfix() const {
    return infix;
}

const string& TPostfix::GetPostfix() const {
    return postfix;
}

string TPostfix::ReadNumber(int& pos) const {
    int start = pos;
    bool dot = false;
    bool hasDigit = false;

    while (pos < static_cast<int>(infix.size())) {
        unsigned char c = infix[pos];
        if (isdigit(c)) {
            hasDigit = true;
        }
        else if (c == '.') {
            if (dot)
                Error("Лишняя точка в числе", pos);
            dot = true;
        }
        else {
            break;
        }
        pos++;
    }

    if (!hasDigit)
        Error("В числе нет цифр", start);

    return infix.substr(start, pos - start);
}

string TPostfix::ReadName(int& pos) const {
    int start = pos;
    while (pos < static_cast<int>(infix.size())) {
        unsigned char c = infix[pos];
        if (!isalnum(c) && c != '_')
            break;
        pos++;
    }
    return infix.substr(start, pos - start);
}

void TPostfix::ToPostfix() {
    int n = static_cast<int>(infix.size());
    TStack<Operation> ops(n + 1);
    bool needOperand = true;
    int last = -1;
    int i = 0;

    while (i < n) {
        unsigned char c = infix[i];
        if (isspace(c)) {
            i++;
            continue;
        }

        int start = i;
        if (isdigit(c) || c == '.') {
            if (!needOperand)
                Error("Пропущена операция", i);
            postfix += ReadNumber(i) + " ";
            needOperand = false;
        }
        else if (isalpha(c) || c == '_') {
            if (!needOperand)
                Error("Пропущена операция", i);
            string name = ReadName(i);
            while (i < n && isspace((unsigned char)infix[i]))
                i++;
            if (name == "exp") {
                if (i == n || infix[i] != '(')
                    Error("После exp нужна открывающая скобка", start);
                ops.Push({'E', start});
            }
            else {
                if (i < n && infix[i] == '(')
                    Error("Неизвестная функция " + name, start);
                postfix += name + " ";
                needOperand = false;
            }
        }
        else if (c == '(') {
            if (!needOperand)
                Error("Пропущена операция", i);
            ops.Push({'(', i});
            i++;
        }
        else if (c == ')') {
            if (needOperand && last >= 0 && infix[last] == '(')
                Error("Пустые скобки", i);
            while (!ops.IsEmpty() && ops.Top().sign != '(') {
                postfix += ops.Pop().sign;
                postfix += ' ';
            }
            if (ops.IsEmpty())
                Error("Лишняя закрывающая скобка", i);
            if (needOperand)
                Error("Перед скобкой нет операнда", i);
            ops.Pop();
            if (!ops.IsEmpty() && ops.Top().sign == 'E') {
                ops.Pop();
                postfix += "exp ";
            }
            i++;
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (needOperand) {
                if (c != '-')
                    Error("Нет операнда перед операцией", i);
                ops.Push({'~', i});
            }
            else {
                while (!ops.IsEmpty() && Priority(ops.Top().sign) >= Priority(c)) {
                    postfix += ops.Pop().sign;
                    postfix += ' ';
                }
                ops.Push({infix[i], i});
                needOperand = true;
            }
            i++;
        }
        else
            Error("Недопустимый символ", i);

        last = start;
    }

    if (last == -1)
        Error("Пустое выражение", 0);
    if (infix[last] == '(')
        Error("Не закрыта скобка", last);
    if (needOperand)
        Error("Нет операнда после операции", last);
    while (!ops.IsEmpty()) {
        Operation op = ops.Pop();
        if (op.sign == '(')
            Error("Не закрыта скобка", op.pos);
        postfix += op.sign;
        postfix += ' ';
    }
    postfix.pop_back();
}

static double ApplyOperation(char sign, double a, double b) {
    switch (sign) {
    case '+':
        return a + b;
    case '-':
        return a - b;
    case '*':
        return a * b;
    case '/':
        if (b == 0)
            throw domain_error("Деление на ноль");
        return a / b;
    default:
        throw invalid_argument("Неизвестная операция");
    }
}

double TPostfix::Calculate(istream& input, ostream& output) const {
    TStack<double> values(static_cast<int>(postfix.size()));
    map<string, double> variables;
    istringstream stream(postfix);
    string token;
    while (stream >> token) {
        double result;
        if (token == "exp" || token == "~") {
            if (values.IsEmpty())
                throw invalid_argument("Нет аргумента для " + token);
            double a = values.Pop();
            if (token == "exp")
                result = exp(a);
            else
                result = -a;
        }
        else if (token.size() == 1 && Priority(token[0]) > 0) {
            if (values.GetSize() < 2)
                throw invalid_argument("Недостаточно операндов для " + token);
            double b = values.Pop();
            double a = values.Pop();
            result = ApplyOperation(token[0], a, b);
        }
        else if (isdigit((unsigned char)token[0]) || token[0] == '.') {
            istringstream number(token);
            if (!(number >> result))
                throw out_of_range("Число вне диапазона double");
        }
        else {
            if (variables.count(token) == 0) {
                output << token << " = " << flush;
                string line;
                if (!getline(input, line))
                    throw runtime_error("Не введено значение " + token);
                istringstream number(line);
                char extra;
                if (!(number >> result) || number >> extra)
                    throw invalid_argument("Неверное значение " + token);
                variables[token] = result;
            }
            result = variables.at(token);
        }
        if (!isfinite(result))
            throw overflow_error("Переполнение при вычислении");
        values.Push(result);
    }
    if (values.GetSize() != 1)
        throw invalid_argument("Некорректное выражение: ожидался один результат");
    return values.Pop();
}
