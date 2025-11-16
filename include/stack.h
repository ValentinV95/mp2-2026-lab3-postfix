#ifndef __TSTACK_H__
#define __TSTACK_H__

const int MaxStackSize = 100;

template <class T>
class TStack
{
    T* pMem;
    int size;
    int top;

public:
    TStack(int s = 10);
    TStack(const TStack& st);
    ~TStack();

    TStack& operator=(const TStack& st);

    bool operator==(const TStack& st) const;
    bool operator!=(const TStack& st) const;

    bool IsEmpty() const;
    bool IsFull() const;

    void Push(const T& val);
    T Pop();
    T Top() const;

    int GetSize() const { return size; }
    int GetTopPos() const { return top; }
};

template <class T>
TStack<T>::TStack(int s)
{
    if (s < 1 || s > MaxStackSize)
        throw "Invalid stack size";

    size = s;
    top = -1;
    pMem = new T[size];
}

template <class T>
TStack<T>::TStack(const TStack& st)
{
    size = st.size;
    top = st.top;
    pMem = new T[size];

    for (int i = 0; i <= top; i++)
        pMem[i] = st.pMem[i];
}

template <class T>
TStack<T>::~TStack()
{
    delete[] pMem;
}

template <class T>
TStack<T>& TStack<T>::operator=(const TStack& st)
{
    if (this == &st)
        return *this;

    if (size != st.size)
    {
        delete[] pMem;
        size = st.size;
        pMem = new T[size];
    }

    top = st.top;

    for (int i = 0; i <= top; i++)
        pMem[i] = st.pMem[i];

    return *this;
}

template <class T>
bool TStack<T>::operator==(const TStack& st) const
{
    if (size != st.size || top != st.top)
        return false;

    for (int i = 0; i <= top; i++)
    {
        if (pMem[i] != st.pMem[i])
            return false;
    }

    return true;
}

template <class T>
bool TStack<T>::operator!=(const TStack& st) const
{
    return !(*this == st);
}

template <class T>
bool TStack<T>::IsEmpty() const
{
    return top == -1;
}

template <class T>
bool TStack<T>::IsFull() const
{
    return top == size - 1;
}

template <class T>
void TStack<T>::Push(const T& val)
{
    if (IsFull())
        throw "Stack overflow";

    top++;
    pMem[top] = val;
}

template <class T>
T TStack<T>::Pop()
{
    if (IsEmpty())
        throw "Stack is empty";

    T val = pMem[top];
    top--;
    return val;
}

template <class T>
T TStack<T>::Top() const
{
    if (IsEmpty())
        throw "Stack is empty";

    return pMem[top];
}

#endif