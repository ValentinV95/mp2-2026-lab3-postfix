// объявление и реализация шаблонного стека
#ifndef STACK_H
#define STACK_H

#include <stdexcept>
#include <string>

template <typename T>
class Stack {
public:
	Stack();
	Stack(const Stack& some);
	Stack& operator=(const Stack& stck);
	~Stack();

	void push(const T& element);
	void pop();
	const T& seetop() const;
	bool isempty() const;
	size_t size() const;
	void clear();
private:
	T* data;
	size_t top;
	size_t capacity;

	void reallocate(size_t newcap);
};

template<typename T>
Stack<T>::Stack() : data(nullptr), top(0), capacity(0) {}

template<typename T>
Stack<T>::Stack(const Stack& some) : data(new T[some.capacity]), top(some.top), capacity(some.capacity){
	for (size_t i = 0; i < top; i++) {
		data[i] = some.data[i];
	}
}

template<typename T>
Stack<T>& Stack<T>::operator=(const Stack& stck) {
	if (this == &stck)
		return *this;
	T* newdata = new T[stck.capacity];
	for (size_t i = 0; i < stck.top; i++) {
		newdata[i] = stck.data[i];
	}
	delete[] data;
	data = newdata;
	top=stck.top;
	capacity = stck.capacity;
	return *this;
}

template<typename T>
Stack<T>::~Stack() {
	delete[] data;
}


// стек поддерживает операции: 
// - вставка элемента, 
template<typename T>
void Stack<T>::push(const T& element) {
	if (top == capacity) {
		if(isempty()) {
			reallocate(1);
		}
		else
		{
			reallocate(capacity * 2);
		}
	}
	data[top++] = element;
}
// - извлечение элемента, 
template<typename T>
void Stack<T>::pop() {
	if(isempty()) {
		throw std::out_of_range("cant pop in empty massive");
	}
	top--;
}
// - просмотр верхнего элемента (без удаления)
template <typename T>
const T& Stack<T>::seetop() const {
	if (top == 0) {
		throw std::out_of_range("stack is empty, nothing to see here");
	}
	return data[top-1];
}
// - проверка на пустоту, 
template <typename T>
bool Stack<T>::isempty() const {
	return top == 0;
}
// - получение количества элементов в стеке
template <typename T>
size_t Stack<T>::size() const{
	return top;
}
// - очистка стека
template<typename T>
void Stack<T>::clear() {
	top = 0;
}
// при вставке в полный стек должна перевыделяться память
template<typename T>
void Stack<T>::reallocate(size_t newcap) {
	T* newdata = new T[newcap];
	for (size_t i = 0; i < top; i++) {
		newdata[i] = data[i];
	}
	delete[] data;
	data = newdata;
	capacity = newcap;
}

#endif