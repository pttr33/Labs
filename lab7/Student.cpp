#include "Student.h"
#include <cstring>

int Student::m_last_id = 0;

Student::Student(const char* name, int course, int group, int record_book_number) :
	m_id(++m_last_id), m_name(nullptr), m_record_book_number(record_book_number) {
	if (record_book_number <= 0)
		throw std::invalid_argument("Номер зачетки должен быть больше нуля");
	set_course(course);
	set_group(group);
	set_name(name);
}

// при копировании номер зачетки остается тем же, а id у копии должен быть свой
Student::Student(const Student& student) :
	Student(student.m_name, student.m_course, student.m_group, student.m_record_book_number) {
}

Student::~Student() {
	delete[] m_name;
}

int Student::get_id() const {
	return m_id;
}

const char* Student::get_name() const {
	return m_name;
}

int Student::get_course() const {
	return m_course;
}

int Student::get_group() const {
	return m_group;
}

int Student::get_record_book_number() const {
	return m_record_book_number;
}

void Student::set_name(const char* name) {
	if (name == nullptr || name[0] == '\0')
		throw std::invalid_argument("Имя не может быть пустым");

	std::size_t size = std::strlen(name) + 1;
	char* new_name = new char[size];
	for (std::size_t i = 0; i < size; i++)
		new_name[i] = name[i];

	delete[] m_name; // удаляю после копирования, тк в set_name можно передать и get_name() этого же студента
	m_name = new_name;
}

void Student::set_course(int course) {
	if (course <= 0)
		throw std::invalid_argument("Номер курса должен быть больше нуля");
	m_course = course;
}

void Student::set_group(int group) {
	if (group <= 0)
		throw std::invalid_argument("Номер группы должен быть больше нуля");
	m_group = group;
}

double Student::get_average_mark() const {
	return 0; // студент еще не сдавал сессию
}

void Student::print(std::ostream& out) const {
	out << "Id: " << m_id << "\tИмя: " << m_name << "\tКурс: " << m_course <<
		"\tГруппа: " << m_group << "\tНомер зачетки: " << m_record_book_number;
}

std::ostream& operator<<(std::ostream& out, const Student& student) {
	// в массиве лежат указатели на Student, поэтому сам вывод сделал через виртуальный метод
	student.print(out);
	return out;
}
