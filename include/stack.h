#ifndef my_stack_h
#define my_stack_h

#include <iostream>
#include <vector>
#include <stdexcept>
#include <algorithm>

using namespace std;


template<typename T>
class TStack
{
    private:
        vector<T> mas;
    
    public:
        TStack() = default;

        ~TStack() = default;

        void push(const T& elem) {
            mas.push_back(elem);
        }

        T pop() {
            if (mas.empty()) {
                throw runtime_error("стэк пуст");
            }
            T last_elem = mas.back();
            mas.pop_back();
            return last_elem;
        }

        const T& top() const{
            if (mas.empty()) {
                throw runtime_error("стэк пуст");
            }
            return mas.back();
        }

        bool isEmpty() const{
            return mas.size() == 0;
        }

        size_t size() const{
            return mas.size();
        }

        void clear() {
            mas.clear();
        }
};