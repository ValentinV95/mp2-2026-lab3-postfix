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
using namespace std;

template <class T>
class Tstack
{
    private:
        T *data;
        size_t size;
        size_t capacity;
        void resize(){
            T *newdata = new T[capacity * 2];
            for (size_t i=0; i < size; i++){
                newdata[i] = data[i];
            }
            capacity *= 2;
            delete[] data;
            data = newdata;
        }
    public:
        Tstack(size_t startsize = 10){
            if(startsize == 0){
                throw invalid_argument("Size must be > 0");
            }
            data = new T[startsize];
            capacity = startsize;
            size = 0;
        }
    bool isEmpty() const{
        return size == 0;
    }

    void clear(){
        if(capacity > 10){
            T *newdata = new T[10];
            delete[] data;
            data = newdata;
            capacity = 10;
        }
        size = 0;
    }

    T top() const{
        if(isEmpty()){
            throw exception("Stack is empty");
        }
        size_t index = size - 1;
        return data[index];
    }

    T pop(){
        if(isEmpty()){
            throw exception("Stack is empty");
        }

        return data[--size];
    }

    void push(const T& elem){

        if(size == capacity){
            resize();
        }
        data[size] = elem;
        size++;
    }

    size_t sizestack() const{
        return size;
    }
    ~Tstack() {
        delete[] data; 
    }
};
