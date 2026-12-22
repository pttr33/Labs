#include "StudentAfterFirstSession.h"

StudentAfterFirstSession::StudentAfterFirstSession(const char* name, int course, int group,
	int record_book_number, const int (&first_marks)[4]) : Student(name, course, group, record_book_number) {
	for (int i = 0; i < 4; i++)
		set_first_mark(i, first_marks[i]);
}

StudentAfterFirstSession::StudentAfterFirstSession(const StudentAfterFirstSession& student) : Student(student) {
	for (int i = 0; i < 4; i++)
		m_first_marks[i] = student.m_first_marks[i];
}

int StudentAfterFirstSession::get_first_mark(int ind) const {
	if (ind < 0 || ind >= 4)
		throw std::out_of_range("В первой сессии 4 оценки, индексация с нуля");
	return m_first_marks[ind];
}

void StudentAfterFirstSession::check_mark(int mark) const {
	if (mark < 0 || mark > 10)
		throw std::invalid_argument("Оценка должна быть от 0 до 10");
}

void StudentAfterFirstSession::set_first_mark(int ind, int mark) {
	if (ind < 0 || ind >= 4)
		throw std::out_of_range("В первой сессии 4 оценки, индексация с нуля");
	check_mark(mark);
	m_first_marks[ind] = mark;
}

double StudentAfterFirstSession::get_average_mark() const {
	int sum = 0;
	for (int i = 0; i < 4; i++)
		sum += m_first_marks[i];
	return sum / 4.0;
}

void StudentAfterFirstSession::print(std::ostream& out) const {
	Student::print(out);
	out << "\nОценки за первую сессию:";
	for (int i = 0; i < 4; i++)
		out << ' ' << m_first_marks[i];
	out << "\tСредний балл за первую сессию: " << StudentAfterFirstSession::get_average_mark();
}

std::ostream& operator<<(std::ostream& out, const StudentAfterFirstSession& student) {
	student.print(out);
	return out;
}
