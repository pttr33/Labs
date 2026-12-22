#pragma once
#include <string>
#include <sstream>
#include <cmath>
#include "Stack.h"

class Calculator {
public:
	Calculator() = default;
	Calculator(const std::string& expression);

	void set_expression(const std::string& expression);
	bool is_correct() const;
	double calculate() const;
private:
	std::string m_postfix;
	int priority(char operation) const;
	std::string to_postfix(const std::string& expression) const;
	double do_operation(double a, double b, char operation) const;
};
