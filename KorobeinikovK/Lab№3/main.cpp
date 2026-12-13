#include "pch.h"
#include <iostream>
#include <string>
#include <stdexcept>
#include "../Sem3/Postfix.h"

using std::cout;
using std::cin;

void InputClear() {
	cin.clear();
	cin.ignore(1000, '\n');
}
int main() {
	std::string str;
	unsigned short choice;
	cout << "===== Postfix calculator =====\n";
	do {
		cout << "--------------------------------------\n";
		cout << "====== MENU ======\n";
		cout << "1. Expression entry\n";
		cout << "0. Exit\n";
		cout << "Your choice: ";
		while (!(cin >> choice)) {
			InputClear();
			cout << "Invalid input. Enter a number: ";
		}
		InputClear();
		switch (choice) {
		case 1:
			cout << "Expression entry: ";
			std::getline(std::cin, str);
			
			try {
				TPostfix calc(str);
				calc.Parse();
				calc.RevPolish();
				unsigned short ch;
				do {
					cout << "--------------------------------------\n";
					cout << "====== MENU ======\n";
					cout << "1. Show the original expression\n";
					cout << "2. Show reverse Polish notation\n";
					cout << "3. Calculate\n";
					cout << "0. Back\n";
					cout << "Your choice: ";
					while (!(cin >> ch)) {
						InputClear();
						cout << "Invalid input. Enter a number: ";
					}
					InputClear();
					switch (ch) {
					case 1:
						cout << "--------------------------------------\n";
						cout << "Original expression: " << calc.GetInfix() << "\n";
						break;
					case 2:
						cout << "--------------------------------------\n";
						cout << "reverse Polish notation: " << calc.GetPostfix() << "\n";
						break;
					case 3:
						cout << "--------------------------------------\n";
						cout << "Result: " << calc.Calculate() << "\n";
						break;
					case 0:
						cout << "Back\n";
						break;
					default:
						cout << "Incorrect selection. Try again\n";
					}
				} while (ch != 0);
			}
			catch (const std::exception& error) { cout << error.what() << "\n"; }
			break;
		case 0:
			cout << "End!\n";
			break;

		default:
			cout << "Incorrect selection. Try again\n";
		}
	} while (choice != 0);
}