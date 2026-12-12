
#ifndef STACK_H
#define STACK_H

template <class T>
class Stack
{
    T* arr;
    int count;
    int maxCap;

public:

    Stack(int size = 100)
    {
        maxCap = size;
        count = 0;
        arr = new T[maxCap];
    }

    void push(T x)
    {
        if (count == maxCap)
            return;

        arr[count] = x;
        count++;
    }

    void pop()
    {
        if (count == 0)
            return;

        count--;
    }

    T top()
    {
        if (count == 0)
            return T();

        return arr[count - 1];
    }

    bool isEmpty()
    {
        return count == 0;
    }

    bool isFull()
    {
        return count == maxCap;
    }

    ~Stack()
    {
        delete[] arr;
    }
};

#endif
