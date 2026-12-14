// объявление и реализация шаблонного стека
// стек поддерживает операции: 
// - вставка элемента, 
// - извлечение элемента, 
// - просмотр верхнего элемента (без удаления)
// - проверка на пустоту, 
// - получение количества элементов в стеке
// - очистка стека
// при вставке в полный стек должна перевыделяться память

#ifndef STACK_H
#define STACK_H

#include <cstddef>
#include <stdexcept>

template <typename T>
class TStack {
private:
	T* mem;
	std::size_t capacity;
	std::size_t count;

	static T* CopyOf(const T* source, std::size_t size, std::size_t newCapacity) {
		T* res = new T[newCapacity];
		for (std::size_t i = 0; i < size; i++) {
			res[i] = source[i];
		}

		return res;
	}

	void Resize(std::size_t newCapacity) {
		T* newMem = CopyOf(mem, count, newCapacity);
		delete[] mem;
		mem = newMem;
		capacity = newCapacity;
	}

	void CheckEmpty() const {
		if (count == 0) {
			throw std::out_of_range("stack is empty");
		}
	}

public:
	explicit TStack(std::size_t startCapacity = 4) : mem(0), capacity(startCapacity), count(0) {
		if (startCapacity == 0) {
			throw std::invalid_argument("stack capacity must be positive");
		}

		mem = new T[capacity];
	}

	TStack(const TStack& other)
		: mem(CopyOf(other.mem, other.count, other.capacity)), capacity(other.capacity), count(other.count) {
	}

	TStack& operator=(const TStack& other) {
		if (this != &other) {
			T* newMem = CopyOf(other.mem, other.count, other.capacity);
			delete[] mem;
			mem = newMem;
			capacity = other.capacity;
			count = other.count;
		}
		return *this;
	}

	~TStack() {
		delete[] mem;
	}

	void Push(const T& value) {
		if (count == capacity) {
			Resize(capacity * 2);
		}
		mem[count++] = value;
	}

	void Pop() {
		CheckEmpty();
		count--;
	}

	T Top() const {
		CheckEmpty();
		return mem[count - 1];
	}

	bool IsEmpty() const {
		return count == 0;
	}

	std::size_t Size() const {
		return count;
	}

	void Clear() {
		count = 0;
	}
};

#endif