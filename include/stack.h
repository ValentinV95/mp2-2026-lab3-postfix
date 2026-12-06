// объявление и реализация шаблонного стека
// стек поддерживает операции: 
// - вставка элемента, 
// - извлечение элемента, 
// есть - просмотр верхнего элемента (без удаления)
// есть - проверка на пустоту, 
// есть - получение количества элементов в стеке
// есть - очистка стека
// при вставке в полный стек должна перевыделяться память

#ifndef __Stack_H__
#define __Stack_H__

#include <stdexcept>
#include <algorithm>

const int MAX_STACK_SIZE = 10000000;

template<typename T>
class TStack
{
	int top;                               //вершина стэка
	size_t memSize;                        //размер стэка
	T* pMem;                               //элементы в стэке

public:
	TStack(size_t _mem = 1) : top(-1) {   //конструктор создания с начальными параметрами
		if ((_mem > 0) && (_mem <= MAX_STACK_SIZE)) {
			memSize = _mem;
			pMem = new T[memSize];
		}
		else
			throw std::invalid_argument("Size of stack should be between 1 and MAX_STACK_SIZE");
	}

	~TStack() { delete[] pMem; }


	TStack(const TStack& other): top(other.top), memSize(other.memSize), pMem(new T[memSize]) {   //конструктор копирования
		if (top >= 0) {
			std::copy(other.pMem, other.pMem + top + 1, pMem);
		}
	}


	TStack(TStack&& temp): top(temp.top), memSize(temp.memSize), pMem(temp.pMem) {    //конструктор перемещения
		temp.pMem = nullptr;
		temp.top = -1;
		temp.memSize = 0;
	}

	//размер и проверка на пустоту
	size_t size() const { return top + 1; }
	bool IsEmpty() const { return top == -1; }

	T Top() const {   //просмотр верхнего элемента 
		if (IsEmpty())
			throw std::out_of_range("Stack is empty");
		return pMem[top];
	}

	T Pop() {   //извлечение элемента
		if (IsEmpty())
			throw std::out_of_range("Stack is empty");
		return pMem[top--];
	}

	void Push(const T& val) {   //вставка элемента
		if (top + 1 == MAX_STACK_SIZE)
			throw std::out_of_range("Stack is overflow");
		
		if (top == memSize - 1) {
			if (memSize * 2 <= MAX_STACK_SIZE) {
				T* tmpMem = new T[memSize * 2];
				std::copy(pMem, pMem + memSize, tmpMem);
				delete[] pMem;
				pMem = tmpMem;
				memSize *= 2;
			}
			else
			{
				T* tmpMem = new T[MAX_STACK_SIZE];
				std::copy(pMem, pMem + memSize, tmpMem);
				delete[] pMem;
				pMem = tmpMem;
				memSize = MAX_STACK_SIZE;
			}
		}
		pMem[++top] = val;
	}

	void Clear() {   //очистка стэка
		top = -1;
	}
};
#endif