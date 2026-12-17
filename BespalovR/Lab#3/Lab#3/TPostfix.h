#pragma once
#include "TStack.h"
#include <iostream>
#include <string>
#include <vector>

class TPostfix{
    //Энам для разделения строки на различные лексемы
    enum TLexType {
        LNUM,
        LVAR,
        LOPER,
        LUMIN,
        LFUNC,
        LLBR,
        LRBR
    };
    //Структура лексемы, хранит её текстовый вид, разновидность, значение для чисел  и позицию в строке
    struct TLexeme {
        std::string text;
        TLexType type;
        double value;
        int pos;
    };
    //Структура ошибки, хранит сообщение об ошибки и позицию лексемы с ошибкой
    struct TError {
        std::string message;
        int pos;
    };
    //Структура переменной, хранит имя и значение переменной
    struct TVariable {
        std::string name;
        double value;
    };
    //Исходная строка
    std::string infix;
    //Исходная строка в векторе разбитая по лексемам
    std::vector<TLexeme> lexemes;
    //ОПЗ по лексемам
    std::vector<TLexeme> postfix;
    //Ошибки
    std::vector<TError> errors;
    //Переменные
    std::vector<TVariable> variables;
    // Возвращает указатель на переменную с данным именем или nullptr.
    const TVariable* FindVariable(const std::string& name) const;
    // Разбивает строку infix на лексемы; распознаёт числа, переменные,
    void Tokenize();
    // Возвращает приоритет операции: 0 - скобка, 1 - + и -, 2 - * и /, 3 - унарный минус, выбрасывает ошибку при любых других лексемах
    int Priority(const TLexeme& lex) const;
    //3. Выполнять предварительную проверку корректности выражения
    bool Validate();
    // Применяет бинарную операцию op к операндам a и b.
    double ApplyOperation(char op, double a, double b) const;
public:
    // Конструктор
    TPostfix(const std::string& expression = "") : infix(expression) {}
    //1. Уметь возвращать пользователю исходное арифметическое выражение
    std::string GetInfix() const { return infix; }
    //2. Уметь возвращать выражение в виде обратной польской записи.
    std::string GetPostfix() const;
    //3. Перевод в обратную польскую запись
    bool ToPostfix();
    //3. Сообщать пользователю вид ошибки и номера символов строки, в которых они были найдены.
    std::string GetErrorsText() const;
    //4. При вычислении арифметического выражения требовать ввод с консоли неизвестных переменных, выбор потоков ввода и вывода ради тестов
    void InputVariables(std::istream& in = std::cin, std::ostream& out = std::cout);
    //4. При вычислении арифметического выражения требовать ввод с консоли неизвестных переменных, бул - требовать или нет повторный ввод переменных
    double Calculate(std::istream& in = std::cin, std::ostream& out = std::cout, bool reread_variables = false);
    // Обнуление значений применений из-за функции повторной их записи в calculate
    void ClearVariables() { variables.clear(); }
};