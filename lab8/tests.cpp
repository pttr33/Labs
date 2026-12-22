#include "Calculator.h"

void check(bool fl, const std::string& str) {
	if (!fl)
		throw std::runtime_error("Не пройден тест: " + str);
}

void test_stack() {
	Stack<double> stack1, stack2;
	check(stack1.is_empty() && stack1.get_size() == 0, "создание пустого стека");
	check(stack1 == stack2 && !(stack1 < stack2), "сравнение пустых стеков");

	stack1.push(1.5);
	stack1 << 2 << 3;
	check(!stack1.is_empty() && stack1.get_size() == 3, "добавление элементов");
	check(stack1[0] == 1.5 && stack1[1] == 2 && stack1[2] == 3, "просмотр элементов");

	Stack<double> stack_copy(stack1);
	check(stack_copy == stack1 && !(stack_copy < stack1), "конструктор копирования");
	double a, b;
	stack1 >> a >> b;
	check(a == 3 && b == 2 && stack1.pop() == 1.5 && stack1.is_empty(), "порядок изъятия элементов");
	check(stack_copy.get_size() == 3 && stack_copy[2] == 3, "изменение исходного стека");

	stack2 << 10;
	stack1 = stack2 = stack_copy;
	check(stack1 == stack_copy && stack2 == stack_copy, "присваивание");
	Stack<double>& same_stack = stack1;
	stack1 = same_stack;
	check(stack1 == stack_copy, "присваивание стека самому себе");
	stack2.pop();
	check(stack2 < stack1 && !(stack1 < stack2) && !(stack2 == stack1), "разная длина стеков");
	stack2 << 4;
	check(stack1 < stack2 && !(stack2 < stack1) && !(stack1 == stack2), "разные элементы стеков");

	Stack<double> stack3;
	for (int i = 0; i < 100; i++)
		stack3 << i;
	check(stack3.get_size() == 100 && stack3[99] == 99, "увеличение размера стека");
	stack1 = stack3;
	for (int i = 99; i >= 0; i--)
		check(stack1.pop() == i, "копирование стека после увеличения размера");
	check(stack3.get_size() == 100, "независимость копии при присваивании");
	stack3 = stack1;
	check(stack3.is_empty(), "присваивание пустого стека");
	stack3 << 5;
	check(stack3.pop() == 5, "добавление после присваивания");

	bool fl = false;
	try {
		stack1 >> a;
	}
	catch (const std::out_of_range&) {
		fl = true;
	}
	check(fl && stack1.is_empty(), "изъятие из пустого стека");

	fl = false;
	try {
		stack2[-1];
	}
	catch (const std::out_of_range&) {
		fl = true;
	}
	check(fl, "отрицательный индекс");

	fl = false;
	try {
		stack2[stack2.get_size()];
	}
	catch (const std::out_of_range&) {
		fl = true;
	}
	check(fl, "выход за границу стека");

	Stack<char> signs;
	signs << '+' << '*';
	check(signs.pop() == '*' && signs.pop() == '+', "стек символов");
}

void test_calculator() {
	Calculator calculator;
	check(!calculator.is_correct(), "выражение не было введено");

	Calculator calculator2("(2+6)/(7-5)");
	check(calculator2.is_correct() && calculator2.calculate() == 4, "пример из условия");
	check(calculator2.calculate() == 4, "повторное вычисление");
	Calculator calculator_copy(calculator2);
	calculator = calculator2;
	calculator2.set_expression("3+");
	check(calculator_copy.calculate() == 4 && calculator.calculate() == 4, "копирование калькулятора");

	std::string str = "1";
	for (int i = 0; i < 30; i++)
		str = "1+(" + str + ")";
	calculator.set_expression(str);
	check(calculator.calculate() == 31, "увеличение обоих стеков при подсчете выражения");

	std::string expressions[] = { "2+3*4", "(2+3)*4", "8/4/2", "7-2-3", "-(2+3)*4",
		"2*(-3)", "5/-2", "-(-2)", " 1,5 + 2.25 ", ".5 + .25", "1/3", "0", "12 + 30", "+2", "3--2" };
	double answers[] = { 14, 20, 1, 2, -20, -6, -2.5, 2, 3.75, 0.75, 1.0 / 3, 0, 42, 2, 5 };
	int n = sizeof(expressions) / sizeof(expressions[0]);
	for (int i = 0; i < n; i++) {
		calculator.set_expression(expressions[i]);
		check(calculator.is_correct(), expressions[i]);
		check(std::abs(calculator.calculate() - answers[i]) < 1e-10, expressions[i]);
	}

	std::string incorrect[] = { "(5+7/2", "3+", "", "   ", "()", "1+()", "2(3)", "(2)3", "(2)(3)",
		"1 2", "5..2", ".", "4,2.1", "a+1", "1+*2", "/3", "3)", "(()", "(*3)", "(+)" };
	n = sizeof(incorrect) / sizeof(incorrect[0]);
	for (int i = 0; i < n; i++) {
		calculator.set_expression(incorrect[i]);
		check(!calculator.is_correct(), "проверка строки " + incorrect[i]);
		bool fl = false;
		try {
			calculator.calculate();
		}
		catch (const std::invalid_argument&) {
			fl = true;
		}
		check(fl, "вычисление неверного выражения " + incorrect[i]);
	}

	bool fl = false;
	calculator.set_expression("5/(3-3)");
	check(calculator.is_correct(), "проверка записи выражения с делением на ноль");
	try {
		calculator.calculate();
	}
	catch (const std::domain_error&) {
		fl = true;
	}
	check(fl, "деление на ноль");

	fl = false;
	calculator.set_expression(std::string(400, '9'));
	try {
		calculator.calculate();
	}
	catch (const std::out_of_range&) {
		fl = true;
	}
	check(fl, "слишком большое число");

	fl = false;
	std::string number = "1" + std::string(200, '0');
	calculator.set_expression(number + "*" + number);
	try {
		calculator.calculate();
	}
	catch (const std::overflow_error&) {
		fl = true;
	}
	check(fl, "переполнение при умножении");

	calculator.set_expression("10-7");
	check(calculator.calculate() == 3, "ввод верного выражения после ошибки");
}
