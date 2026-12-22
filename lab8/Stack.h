#pragma once
#include <climits>
#include <stdexcept>

// один стек нужен для чисел, второй для знаков действий, поэтому сделал его шаблонным
template <class T>
class Stack {
public:
	Stack();
	Stack(const Stack& stack);
	~Stack();

	void push(T elem);
	T pop();
	int get_size() const;
	bool is_empty() const;

	Stack& operator<<(T elem);
	Stack& operator>>(T& elem);
	Stack& operator=(const Stack& stack);
	bool operator<(const Stack& stack) const;
	bool operator==(const Stack& stack) const;
	T operator[](int ind) const;
private:
	T* m_arr;
	int m_size;
	int m_capacity;
	void copy_arr(const T* arr, int size, int capacity);
};

template <class T>
Stack<T>::Stack() {
	m_size = 0;
	m_capacity = 10;
	m_arr = new T[m_capacity];
}

template <class T>
Stack<T>::Stack(const Stack& stack) {
	m_arr = nullptr;
	copy_arr(stack.m_arr, stack.m_size, stack.m_capacity);
}

template <class T>
Stack<T>::~Stack() {
	delete[] m_arr;
}

template <class T>
void Stack<T>::copy_arr(const T* arr, int size, int capacity) {
	T* new_arr = new T[capacity];
	try {
		for (int i = 0; i < size; i++)
			new_arr[i] = arr[i];
	}
	catch (...) {
		delete[] new_arr;
		throw;
	}
	delete[] m_arr;
	m_arr = new_arr;
	m_size = size;
	m_capacity = capacity;
}

template <class T>
void Stack<T>::push(T elem) {
	if (m_size == m_capacity) {
		if (m_capacity > INT_MAX / 2)
			throw std::length_error("Не удалось увеличить размер стека");
		copy_arr(m_arr, m_size, m_capacity * 2); // размер увеличиваю в 2 раза, как при вводе строки в 4-й лабе
	}
	m_arr[m_size] = elem;
	m_size++;
}

template <class T>
T Stack<T>::pop() {
	if (is_empty())
		throw std::out_of_range("Стек пуст");
	m_size--;
	return m_arr[m_size];
}

template <class T>
int Stack<T>::get_size() const {
	return m_size;
}

template <class T>
bool Stack<T>::is_empty() const {
	return m_size == 0;
}

template <class T>
Stack<T>& Stack<T>::operator<<(T elem) {
	push(elem);
	return *this;
}

template <class T>
Stack<T>& Stack<T>::operator>>(T& elem) {
	elem = pop();
	return *this;
}

template <class T>
Stack<T>& Stack<T>::operator=(const Stack& stack) {
	if (this != &stack)
		copy_arr(stack.m_arr, stack.m_size, stack.m_capacity);
	return *this;
}

template <class T>
bool Stack<T>::operator<(const Stack& stack) const {
	// сравниваю с первого добавленного элемента, как при сравнении строк
	for (int i = 0; i < m_size && i < stack.m_size; i++) {
		if (m_arr[i] != stack.m_arr[i])
			return m_arr[i] < stack.m_arr[i];
	}
	return m_size < stack.m_size;
}

template <class T>
bool Stack<T>::operator==(const Stack& stack) const {
	if (m_size != stack.m_size)
		return false;
	for (int i = 0; i < m_size; i++) {
		if (m_arr[i] != stack.m_arr[i])
			return false;
	}
	return true;
}

template <class T>
T Stack<T>::operator[](int ind) const {
	if (ind < 0 || ind >= m_size)
		throw std::out_of_range("Неверный индекс элемента стека");
	return m_arr[ind]; // нулевой элемент - дно стека
}
