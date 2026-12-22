#include <iostream>
#include <clocale>
#include <string>
#include "StudentAfterSecondSession.h"
#ifdef _WIN32
#include <windows.h>
#endif

Student* read_student() {
	std::string name;
	int course, group, record_book_number, count_sessions;

	std::cout << "Введите имя студента:\n";
	std::getline(std::cin >> std::ws, name);
	std::cout << "Введите курс, группу и номер зачетки:\n";
	if (!(std::cin >> course >> group >> record_book_number))
		throw std::invalid_argument("Нужно было ввести 3 целых числа");

	std::cout << "Введите количество сданных сессий (0, 1 или 2):\n";
	if (!(std::cin >> count_sessions) || count_sessions < 0 || count_sessions > 2)
		throw std::invalid_argument("Неверное количество сессий");

	if (count_sessions == 0)
		return new Student(name.c_str(), course, group, record_book_number);

	int first_marks[4], second_marks[5];
	std::cout << "Введите 4 оценки за первую сессию:\n";
	for (int i = 0; i < 4; i++) {
		if (!(std::cin >> first_marks[i]))
			throw std::invalid_argument("Не удалось считать оценки за первую сессию");
	}

	if (count_sessions == 1)
		return new StudentAfterFirstSession(name.c_str(), course, group, record_book_number, first_marks);

	std::cout << "Введите 5 оценок за вторую сессию:\n";
	for (int i = 0; i < 5; i++) {
		if (!(std::cin >> second_marks[i]))
			throw std::invalid_argument("Не удалось считать оценки за вторую сессию");
	}

	return new StudentAfterSecondSession(name.c_str(), course, group, record_book_number, first_marks, second_marks);
}

void print_average(double sum, int count) {
	if (count == 0)
		std::cout << "нет оценок\n";
	else
		std::cout << sum / count << '\n';
}

void print_result(Student* arr[], int n) {
	for (int i = 0; i < n; i++)
		std::cout << '\n' << *arr[i] << '\n';

	int group;
	std::cout << "\nВведите номер группы, для которой нужно посчитать средний балл:\n";
	if (!(std::cin >> group) || group <= 0)
		throw std::invalid_argument("Неверный номер группы");

	double sum_first = 0, sum_year = 0, sum_arr = 0, sum_marks = 0;
	int count_first = 0, count_year = 0, count_students = 0, count_marks = 0;
	bool is_group_exist = false;

	for (int i = 0; i < n; i++) {
		if (arr[i]->get_group() == group)
			is_group_exist = true;

		StudentAfterFirstSession* first = dynamic_cast<StudentAfterFirstSession*>(arr[i]);
		if (first == nullptr)
			continue; // если студент еще не сдавал сессию, то при подсчете среднего я его не учитывал

		StudentAfterSecondSession* second = dynamic_cast<StudentAfterSecondSession*>(arr[i]);
		double average = arr[i]->get_average_mark();
		sum_arr += average;
		count_students++;

		int count = (second == nullptr) ? 4 : 9;
		sum_marks += average * count;
		count_marks += count;

		if (arr[i]->get_group() != group)
			continue;

		// у студентов после двух сессий обычный вызов get_average_mark() вернул бы средний балл за год
		sum_first += first->StudentAfterFirstSession::get_average_mark();
		count_first++;
		if (second != nullptr) {
			sum_year += average;
			count_year++;
		}
	}

	if (!is_group_exist) {
		std::cout << "В массиве нет студентов из этой группы\n";
	}
	else {
		std::cout << "Средний балл в группе " << group << " после первой сессии: ";
		print_average(sum_first, count_first);
		std::cout << "Средний балл в группе " << group << " после двух сессий: ";
		print_average(sum_year, count_year);
	}

	// у студентов разное количество оценок, поэтому для массива я посчитал средний балл двумя способами
	std::cout << "\nСредний балл для массива (по студентам): ";
	print_average(sum_arr, count_students);
	std::cout << "Средний балл для массива (по всем оценкам): ";
	print_average(sum_marks, count_marks);
}

void example() {
	Student student1("Иван", 1, 10, 101);
	StudentAfterFirstSession student2("Анна", 1, 10, 102, { 10, 9, 10, 9 });
	StudentAfterSecondSession student3("Артем", 1, 10, 103, { 5, 6, 7, 6 }, { 9, 10, 10, 9, 10 });
	StudentAfterSecondSession student4("Ольга", 1, 10, 104, { 8, 8, 8, 8 }, { 7, 7, 6, 5, 6 });
	StudentAfterFirstSession student5("Никита", 1, 11, 105, { 7, 7, 8, 8 });

	Student* arr[] = { &student1, &student2, &student3, &student4, &student5 };
	print_result(arr, 5);
}

int main()
{
	std::setlocale(LC_ALL, "Russian");
#ifdef _WIN32
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
#endif

	Student** arr = nullptr;
	int n, count = 0;
	try {
		std::cout << "Введите количество студентов или 0 для примера с группами 10 и 11:\n";
		if (!(std::cin >> n) || n < 0)
			throw std::invalid_argument("Неверное количество студентов");

		if (n == 0) {
			example();
		}
		else {
			arr = new Student*[n];
			for (int i = 0; i < n; i++) {
				std::cout << "\nСтудент номер " << i + 1 << ":\n";
				arr[i] = read_student();
				count++; // если ввод прервется, удалить надо будет только уже созданных студентов
			}
			print_result(arr, n);
		}
	}
	catch (const std::exception& e) {
		std::cout << e.what() << std::endl;
	}

	for (int i = 0; i < count; i++)
		delete arr[i];
	delete[] arr;
	return 0;
}
