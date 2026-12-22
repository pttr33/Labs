#include "Calculator.h"
#include <cctype>

Calculator::Calculator(const std::string& expression) {
	set_expression(expression);
}

void Calculator::set_expression(const std::string& expression) {
	m_postfix = to_postfix(expression);
}

bool Calculator::is_correct() const {
	// здесь проверяю саму запись, деление на ноль проверяется при подсчете
	return !m_postfix.empty();
}

int Calculator::priority(char operation) const {
	if (operation == '~')
		return 3;
	if (operation == '*' || operation == '/')
		return 2;
	if (operation == '+' || operation == '-')
		return 1;
	return 0;
}

std::string Calculator::to_postfix(const std::string& expression) const {
	Stack<char> operations;
	std::string str;
	bool is_number_expected = true;

	// заодно с проверкой перевожу выражение в обратную польскую запись, например 2+3*4 в 2 3 4 * +
	// если где-то встретилась ошибка, возвращаю пустую строку
	std::size_t i = 0;
	while (i < expression.size()) {
		char c = expression[i];
		if (std::isspace((unsigned char)c)) {
			i++;
			continue;
		}
		if (('0' <= c && c <= '9') || c == '.' || c == ',') {
			if (!is_number_expected)
				return ""; // например 2 3 или (1+2)3

			bool is_digit_exist = false, is_point_exist = false;
			while (i < expression.size()) {
				c = expression[i];
				if ('0' <= c && c <= '9') {
					is_digit_exist = true;
					str += c;
				}
				else if (c == '.' || c == ',') {
					if (is_point_exist)
						return "";
					is_point_exist = true;
					str += '.';
				}
				else
					break;
				i++;
			}
			if (!is_digit_exist)
				return "";
			str += ' ';
			is_number_expected = false;
			continue;
		}

		i++;
		if (c == '(') {
			if (!is_number_expected)
				return "";
			operations << c;
		}
		else if (c == ')') {
			if (is_number_expected)
				return "";
			while (!operations.is_empty() && operations[operations.get_size() - 1] != '(') {
				str += operations.pop();
				str += ' ';
			}
			if (operations.is_empty())
				return "";
			operations.pop(); // убираю открывающую скобку
		}
		else if (c == '+' || c == '-' || c == '*' || c == '/') {
			if (is_number_expected) {
				if (c == '-')
					operations << '~'; // чтобы отличать минус перед числом или скобкой от вычитания
				else if (c != '+')
					return "";
				continue;
			}

			// при равном приоритете первым выполняется действие слева, например 8/4/2 = (8/4)/2
			while (!operations.is_empty() && priority(operations[operations.get_size() - 1]) >= priority(c)) {
				str += operations.pop();
				str += ' ';
			}
			operations << c;
			is_number_expected = true;
		}
		else
			return "";
	}

	if (is_number_expected)
		return "";
	while (!operations.is_empty()) {
		char operation;
		operations >> operation;
		if (operation == '(')
			return "";
		str += operation;
		str += ' ';
	}
	return str;
}

double Calculator::do_operation(double a, double b, char operation) const {
	if (operation == '+')
		return a + b;
	if (operation == '-')
		return a - b;
	if (operation == '*')
		return a * b;
	if (b == 0)
		throw std::domain_error("Делить на ноль нельзя");
	return a / b;
}

double Calculator::calculate() const {
	if (!is_correct())
		throw std::invalid_argument("Неверное выражение");

	Stack<double> numbers;
	std::stringstream in(m_postfix);
	std::string str;
	while (in >> str) {
		if (str == "~") {
			numbers.push(-numbers.pop());
		}
		else if (str == "+" || str == "-" || str == "*" || str == "/") {
			double a, b;
			numbers >> b >> a; // сначала из стека достанется второе число
			double result = do_operation(a, b, str[0]);
			if (!std::isfinite(result))
				throw std::overflow_error("Результат слишком большой");
			numbers << result;
		}
		else {
			double number;
			std::stringstream in_number(str);
			if (!(in_number >> number))
				throw std::out_of_range("Число слишком большое");
			numbers << number;
		}
	}
	return numbers.pop();
}
