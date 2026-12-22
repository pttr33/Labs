#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <stdexcept>

class Student {
public:
	Student() = delete;
	Student(const char* name, int course, int group, int record_book_number);
	Student(const Student& student);
	virtual ~Student();

	int get_id() const;
	const char* get_name() const;
	int get_course() const;
	int get_group() const;
	int get_record_book_number() const;

	void set_name(const char* name);
	void set_course(int course);
	void set_group(int group);

	virtual double get_average_mark() const;
	friend std::ostream& operator<<(std::ostream& out, const Student& student);
protected:
	virtual void print(std::ostream& out) const;
private:
	static int m_last_id;
	const int m_id;
	char* m_name;
	int m_course;
	int m_group;
	const int m_record_book_number;
};

#endif
