// объявление и реализация шаблонного стека
// стек поддерживает операции: 
// - вставка элемента, 
// - извлечение элемента, 
// - просмотр верхнего элемента (без удаления)
// - проверка на пустоту, 
// - получение количества элементов в стеке
// - очистка стека
// при вставке в полный стек должна перевыделяться память

#include <iostream>
#include <stdexcept>
#include <algorithm>

using namespace std;

template<typename T>
class TStack
{
private:
	size_t size;
	size_t capasity;
	T* arrptr;

public:
	TStack() {
		arrptr = nullptr;
		size = 0;
		capasity = 0;
	}

	TStack(size_t _size) {


		arrptr = new T[_size];
		size = 0;
		capasity = _size;
	}

	TStack(const TStack& st) {
		capasity = st.capasity;
		size = st.size;
		arrptr = new T[capasity];
		for (size_t i = 0; i < size; i++) {
			arrptr[i] = st.arrptr[i];
		}
	}
	TStack(TStack&& st) {
		capasity = st.capasity;
		size = st.size;
		arrptr = st.arrptr;
		st.size = 0;
		st.capasity	= 0;
		st.arrptr = nullptr;
	}

	~TStack() {
		delete[] arrptr;
		
	}

	TStack& operator=(const TStack& st) {
		
		if (this == &st) {
			return *this;
		}
		
		T* new_arr = new T[st.capasity];
		
		for (size_t i = 0; i < st.size; i++) {
			new_arr[i] = st.arrptr[i];
		}

		delete[] arrptr;
		arrptr = new_arr;
		size = st.size;
		capasity = st.capasity;

		return *this;
	}
	TStack& operator=(TStack&& st) {
	
		if (this == &st) {
			return *this;
		}

		delete[] arrptr;
		arrptr = st.arrptr;
		size = st.size;
		capasity = st.capasity;

		st.size = 0;
		st.capasity = 0;
		st.arrptr = nullptr;


		return *this;

	}

	size_t GetSize() const { return size; }
	size_t GetCapasity() const{ return capasity; }

	void push_back(T obj) {

		if (capasity > size) {
			arrptr[size] = obj;
			size++;
		}
		else {
			size_t new_capasity = 0;

			if (capasity % 2 == 0 && capasity != 0) {
				new_capasity = capasity + capasity / 2;
			}
			else if (capasity == 0) {
				new_capasity = 10;
			}
			else
			{
				new_capasity = capasity + (capasity + 1) / 2;
			}

			T* new_arr = new T[new_capasity];
			for (size_t i = 0; i < size; i++) {
				new_arr[i] = arrptr[i];
			}
			delete[] arrptr;
			arrptr = new_arr;
			capasity = new_capasity;

			arrptr[size] = obj;

			size++;


		}

	}
	
	T pop() { // добавить в топ и поп проверку на не пустоту если пустой то ошибку
		if (size == 0) throw out_of_range("stack is empty");

		try {
			return arrptr[(size--) - 1];
		}
		catch(...){
			size++;
			throw;
		}
	}

	T top() const { 
		if (size == 0) throw out_of_range("stack is empty");
		return arrptr[size - 1];
	}

	bool IsEmpty() const {
		if (size == 0) return 1;
		else return 0;
	}

	void clr() {
		size = 0;
	}
};

