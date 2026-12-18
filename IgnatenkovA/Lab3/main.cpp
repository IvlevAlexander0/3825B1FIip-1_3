#include "tpostfix.h"
#include <iomanip>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::string line;
    std::cout << "Введите выражение (пустая строка для выхода)\n";
    while (std::cout << "> " && std::getline(std::cin, line) && !line.empty()) {
        try {
            TPostfix expr(line);
            std::cout << "Выражение: " << expr.GetInfix() << '\n';
            std::cout << "ОПЗ: " << expr.GetPostfix() << '\n';
            double result = expr.Calculate();
            std::cout << "Результат: " << std::setprecision(15) << result << '\n';
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << '\n';
        }
    }
}
