// объявление и реализация шаблонного стека
// стек поддерживает операции: 
// - вставка элемента, 
// - извлечение элемента, 
// - просмотр верхнего элемента (без удаления)
// - проверка на пустоту, 
// - получение количества элементов в стеке
// - очистка стека
// при вставке в полный стек должна перевыделяться память
#ifndef __STACK_H__
#define __STACK_H__

#include <iostream>
#include <stdexcept>

using namespace std;

template <typename T>
class TStack 
{
private:
	T* v;
	int size;
	int end;
public:
	TStack(int n = 10) {
		if (n <= 0) {
			throw invalid_argument("Stack size must be positive");
		}
		size = n;
		end = 0;
		v = new T[size];
	};
	TStack(const TStack& s) {
		size = s.size;
		end = s.end;
		v = new T[size];
		for (int i = 0; i < end; i++) {
			v[i] = s.v[i];
		}
	};
	~TStack() {
		delete[] v;
	};
	TStack& operator=(const TStack& s) {
		if (this == &s) {
			return *this;
		}
		delete[] v;
		size = s.size;
		end = s.end;
		v = new T[size];
		for (int i = 0; i < end; i++) {
			v[i] = s.v[i];
		}
		return *this;
	};

	void Push(const T& a) {
		if (end == size) {
			int newSize = size * 2;
			T* newv = new T[newSize];
			for (int i = 0; i < end; i++) {
				newv[i] = v[i];
			}
			delete[] v;
			v = newv;
			size = newSize;
		}
		v[end++] = a;
	};
	T Pop() {
		if (IsEmpty()) {
			throw out_of_range("Stack is empty");
		}
		return v[--end];
	};
	T Top() const{
		if (IsEmpty()) {
			throw out_of_range("Stack is empty");
		}
		return v[end - 1];
	};
	bool IsEmpty() const {
		return end == 0;
	};
	int Size() const {
		return end;
	};
	void Clear() {
		end = 0;
	};
};

#endif