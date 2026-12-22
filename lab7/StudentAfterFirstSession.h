#ifndef STUDENT_AFTER_FIRST_SESSION_H
#define STUDENT_AFTER_FIRST_SESSION_H

#include "Student.h"

class StudentAfterFirstSession : public Student {
public:
	StudentAfterFirstSession() = delete;
	// по ссылке можно передать именно массив из 4 оценок, его длину отдельно вводить не нужно
	StudentAfterFirstSession(const char* name, int course, int group, int record_book_number,
		const int (&first_marks)[4]);
	StudentAfterFirstSession(const StudentAfterFirstSession& student);

	int get_first_mark(int ind) const;
	void set_first_mark(int ind, int mark);

	double get_average_mark() const override;
	friend std::ostream& operator<<(std::ostream& out, const StudentAfterFirstSession& student);
protected:
	void print(std::ostream& out) const override;
	void check_mark(int mark) const;
private:
	int m_first_marks[4];
};

#endif
