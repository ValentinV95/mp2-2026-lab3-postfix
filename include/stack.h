// объ€вление и реализаци€ шаблонного стека
// стек поддерживает операции: 
// - вставка элемента, +
// - извлечение элемента, +
// - просмотр верхнего элемента (без удалени€) +
// - проверка на пустоту, +
// - получение количества элементов в стеке +
// - очистка стека +
// при вставке в полный стек должна перевыдел€тьс€ пам€ть +
#ifndef __STACK_H__
#define __STACK_H__

#include <stdexcept>

template <typename T>
class TStack {
	int top;
	int memSize;
	T* pMem;

public:
	TStack(int _memSize = 1){
		if (_memSize <= 0)
			throw std::invalid_argument("error");
		top = -1;
		memSize = _memSize;
		pMem = new T[memSize];
	}

	//конструктор копировани€
	TStack(const TStack& s) {
		memSize = s.memSize;
		top = s.top;
		pMem = new T[memSize];
		for (int i = 0; i <= top; i++)
			pMem[i] = s.pMem[i];
	}

	~TStack() {
		delete[] pMem;
	}


	TStack& operator=(const TStack& s)
	{
		if (this != &s) {
			delete[] pMem;
			memSize = s.memSize;
			top = s.top;
			pMem = new T[memSize];
			for (int i = 0; i <= top; i++)
				pMem[i] = s.pMem[i];
		}
		return *this;
	}


	//получение количества элементов в стеке
	size_t size() const {
		return top + 1;
	}

	//проверка на пустоту
	bool IsEmpty() const {
		return top == -1;
	}

	bool IsFull() const {
		return top == memSize - 1;
	}

	//просмотр верхнего элемента (без удалени€)
	T Top() {
		if (IsEmpty())
			throw std::out_of_range("error");
		return pMem[top];
	}

	//извлечение элемента
	T Pop() {
		if (IsEmpty())
			throw std::out_of_range("error");
		return pMem[top--];
	}

	//вставка элемента с перевыделением пам€ти
	void Push(const T& val) {
		if (IsFull()) {
			T* tmp = new T[memSize * 2];
			for (int i = 0; i < memSize; i++) {
				tmp[i] = pMem[i];
			}
			delete[] pMem;
			pMem = tmp;
			memSize *= 2;
		}
		pMem[++top] = val;
	}

	//очистка стека
	void Clear() {
		top = -1;
	}

};
#endif