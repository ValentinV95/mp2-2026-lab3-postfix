// ���������� � ���������� ���������� �����
// ���� ������������ ��������: 
// - ������� ��������, 
// - ���������� ��������, 
// - �������� �������� �������� (��� ��������)
// - �������� �� �������, 
// - ��������� ���������� ��������� � �����
// - ������� �����
// ��� ������� � ������ ���� ������ �������������� ������

#ifndef __Stack_H__
#define __Stack_H__

#include <stdexcept>

template <class T>
class TStack {
private:
    T* data;
    int size;
    int capacity;
public:
    TStack() {
        size = 0;
        capacity = 2;
        data = new T[capacity];
    }
    TStack(const TStack& s) {
        size = s.size;
        capacity = s.capacity;
        data = new T[capacity];

        for (int i = 0; i < size; i++) {
            data[i] = s.data[i];
        }
    }

    TStack& operator=(const TStack& s) {
        if (this == &s)
            return *this;

        T* newData = new T[s.capacity];

        for (int i = 0; i < s.size; i++)
            newData[i] = s.data[i];

        delete[] data;
        data = newData;
        size = s.size;
        capacity = s.capacity;

        return *this;
    }

    ~TStack() {
        delete[] data;
    }

    bool isEmpty() {
        return !size;
    }

    int getSize() {
        return size;
    }

    void clear() {
        size = 0;
    }

    void push(T elem) {
        if (size == capacity) {
            int new_capacity = capacity * 2;
            T* new_data = new T[new_capacity];
            for (int i = 0; i < size; i++) {
                new_data[i] = data[i];
            }
            delete[] data;
            data = new_data;
            capacity = new_capacity;

        }
        data[size++] = elem;
    }

    T top() {
        if (isEmpty()) {
            throw std::out_of_range("Stack is empty");
        }
        return data[size - 1];
    }

    T pop() {
        if (isEmpty()) {
            throw std::out_of_range("Stack is empty");
        }
        return data[--size];
    }
};

#endif