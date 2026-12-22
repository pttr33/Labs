#include <iostream>
#include <clocale>
#include <iomanip>
#include "Calculator.h"
#ifdef _WIN32
#include <windows.h>
#endif

void test_stack();
void test_calculator();

int main(int argc, char* argv[])
{
	std::setlocale(LC_ALL, "Russian");
#ifdef _WIN32
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
#endif

	if (argc == 2 && std::string(argv[1]) == "--test") {
		try {
			test_stack();
			std::cout << "Все тесты стека пройдены\n";
			test_calculator();
			std::cout << "Все тесты калькулятора пройдены\n";
		}
		catch (const std::exception& e) {
			std::cout << e.what() << std::endl;
			return 1;
		}
		return 0;
	}

	Calculator calculator;
	std::string str;
	while (true) {
		std::cout << "Введите выражение или пустую строку для завершения программы:\n";
		if (!std::getline(std::cin, str) || str.empty())
			break;

		try {
			calculator.set_expression(str);
			if (!calculator.is_correct()) {
				std::cout << "Неверное выражение\n\n";
				continue;
			}
			double result = calculator.calculate();
			std::cout << "Ответ: " << std::setprecision(15) << result << "\n\n";
		}
		catch (const std::exception& e) {
			std::cout << e.what() << std::endl;
		}
	}

	return 0;
}
