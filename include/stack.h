// ���������� � ���������� ���������� �����
// ���� ������������ ��������: 
// - ������� ��������, 
// - ���������� ��������, 
// - �������� �������� �������� (��� ��������)
// - �������� �� �������, 
// - ��������� ���������� ��������� � �����
// - ������� �����
// ��� ������� � ������ ���� ������ �������������� ������

#include <stdexcept> 
#include <cstddef>

template<typename T>
class TStack
{
private:
	T* aptr;
	size_t size;
	size_t allocate;
public:
	TStack() {
		aptr = nullptr;
		size = 0;
		allocate = 0;
	}
	TStack(size_t size_tmp) {
		aptr = new T[size_tmp];
		size = 0;
		allocate = size_tmp;
	}
	~TStack() {
		delete[] aptr;
	}
	TStack(const TStack& x) {
		size = x.size;
		allocate = x.allocate;
		aptr = new T[allocate];
		for (size_t i = 0; i < size; i++) {
			aptr[i] = x.aptr[i];
		}
	}
	TStack(TStack&& x) {
		aptr = x.aptr;
		size = x.size; 
		allocate = x.allocate;
		x.aptr = nullptr; 
		x.size = 0;
		x.allocate = 0;
	}
	TStack& operator=(const TStack& x) {
		if (this == &x) {
			return *this;
		}
		T* newPtr = new T[x.allocate];
		for (size_t i = 0; i < x.size; ++i) {
			newPtr[i] = x.aptr[i];
		}
		delete[] aptr;
		aptr = newPtr;
		size = x.size;
		allocate = x.allocate;

		return *this;
	}

	TStack& operator=(TStack&& x) {
		if (this != &x) {
			delete[] aptr;
			aptr = x.aptr; 
			size = x.size; 
			allocate = x.allocate;
			x.aptr = nullptr; 
			x.size = 0; 
			x.allocate = 0;
		}
		return *this;
	}
	void push_back(T add_el) {
		if (allocate > size) {
			aptr[size] = add_el;
			size++;
		}
		else{
			if (allocate == 0) {
				allocate = 10;
			}
			else if (allocate % 2 == 0) {
				allocate += allocate / 2;
			}
			else
			{
				allocate += (allocate + 1) / 2;
			}
			T* new_aptr = new T[allocate];
			for (size_t i = 0; i < size; i++) {
				new_aptr[i] = aptr[i];
			}
			delete[] aptr;
			aptr = new_aptr;
			aptr[size] = add_el;
			size++;
		}
	}
	T pop_back() {
		if (size == 0) throw std::out_of_range("stack is empty");
		size--;
		return aptr[size];
	}
	T top() const {
		if (size == 0) throw std::out_of_range("stack is empty");
		return aptr[size - 1];
	}
	bool isEmpty() const{
		return size == 0 ? 1 : 0;
	}
	size_t getSize() const {
		return size;
	}
	size_t getAllocate() const {
		return allocate;
	}
	void clr() {
		delete[] aptr;
		aptr = nullptr;
		size = 0;
		allocate = 0;
	}
};