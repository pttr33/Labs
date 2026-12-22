#ifndef STUDENT_AFTER_SECOND_SESSION_H
#define STUDENT_AFTER_SECOND_SESSION_H

#include "StudentAfterFirstSession.h"

class StudentAfterSecondSession : public StudentAfterFirstSession {
public:
	StudentAfterSecondSession() = delete;
	StudentAfterSecondSession(const char* name, int course, int group, int record_book_number,
		const int (&first_marks)[4], const int (&second_marks)[5]);
	StudentAfterSecondSession(const StudentAfterSecondSession& student);

	int get_second_mark(int ind) const;
	void set_second_mark(int ind, int mark);

	double get_average_mark() const override;
	friend std::ostream& operator<<(std::ostream& out, const StudentAfterSecondSession& student);
protected:
	void print(std::ostream& out) const override;
private:
	int m_second_marks[5];
};

#endif
