#include "StudentAfterSecondSession.h"

StudentAfterSecondSession::StudentAfterSecondSession(const char* name, int course, int group,
	int record_book_number, const int (&first_marks)[4], const int (&second_marks)[5]) :
	StudentAfterFirstSession(name, course, group, record_book_number, first_marks) {
	for (int i = 0; i < 5; i++)
		set_second_mark(i, second_marks[i]);
}

StudentAfterSecondSession::StudentAfterSecondSession(const StudentAfterSecondSession& student) :
	StudentAfterFirstSession(student) {
	for (int i = 0; i < 5; i++)
		m_second_marks[i] = student.m_second_marks[i];
}

int StudentAfterSecondSession::get_second_mark(int ind) const {
	if (ind < 0 || ind >= 5)
		throw std::out_of_range("Во второй сессии 5 оценок, индексация с нуля");
	return m_second_marks[ind];
}

void StudentAfterSecondSession::set_second_mark(int ind, int mark) {
	if (ind < 0 || ind >= 5)
		throw std::out_of_range("Во второй сессии 5 оценок, индексация с нуля");
	check_mark(mark);
	m_second_marks[ind] = mark;
}

double StudentAfterSecondSession::get_average_mark() const {
	// в первой сессии 4 оценки, во второй 5, поэтому просто сложить два средних и поделить на 2 нельзя
	int sum = 0;
	for (int i = 0; i < 4; i++)
		sum += get_first_mark(i);
	for (int i = 0; i < 5; i++)
		sum += m_second_marks[i];
	return sum / 9.0;
}

void StudentAfterSecondSession::print(std::ostream& out) const {
	StudentAfterFirstSession::print(out);
	out << "\nОценки за вторую сессию:";
	for (int i = 0; i < 5; i++)
		out << ' ' << m_second_marks[i];
	out << "\tСредний балл за год: " << get_average_mark();
}

std::ostream& operator<<(std::ostream& out, const StudentAfterSecondSession& student) {
	student.print(out);
	return out;
}
