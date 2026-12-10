// ���������� � ���������� ���������� �����
// ���� ������������ ��������: 
// - ������� ��������, 
// - ���������� ��������, 
// - �������� �������� �������� (��� ��������)
// - �������� �� �������, 
// - ��������� ���������� ��������� � �����
// - ������� �����
// ��� ������� � ������ ���� ������ �������������� ������
#ifndef STACK_H
#define STACK_H
#include <stdexcept>
#include <cstddef>

using std::size_t;
using std::underflow_error;

template <class T>
class TStack{
private:
    T* data;
    size_t size;
    size_t capacity;

public:
    explicit TStack(size_t maxSize = 2){
        size = 0;
        capacity = maxSize;
        if(capacity == 0)
            capacity = 1;
        data = new T[capacity];
    }

    TStack(const TStack& stack){
        size = stack.size;
        capacity = stack.capacity;
        data = new T[capacity];

        for(size_t i = 0; i < size;i++)
            data[i] = stack.data[i];
    }

    TStack& operator=(const TStack& stack){
        if(this == &stack)
            return *this;
        T* newData = new T[stack.capacity];
        for(size_t i = 0; i < stack.size; i++)
            newData[i] = stack.data[i];

        delete[] data;

        data = newData;
        size = stack.size;
        capacity = stack.capacity;
        return *this;
    }

    ~TStack(){
        delete[] data;
    }

    void Push(const T& value){
        if(IsFull()){
            size_t newCapacity = capacity * 2;
            T* newData = new T[newCapacity];
            for(size_t i = 0; i < size;i++)
                newData[i] = data[i];

            delete[] data;
            data = newData;
            capacity = newCapacity;
        }
        data[size] = value;
        size++;
    }

    T Pop(){
        if(IsEmpty())
            throw underflow_error("Стек пустой");
        size--;
        
        return data[size];
    }

    T& Top(){
        if(IsEmpty())
            throw underflow_error("Стек пустой");
        return data[size-1];
    }

    const T& Top() const{
        if(IsEmpty())
            throw underflow_error("Стек пустой");
        return data[size-1];
    }

    bool IsEmpty() const{
        return size == 0;
    }
    
    bool IsFull() const{
        return size == capacity;
    }

    size_t GetSize() const{
        return size;
    }

    size_t GetMaxSize() const{
        return capacity;
    }
    void Clear(){
        size = 0;
    }
};
#endif