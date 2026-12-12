
#ifndef QUEUE_H
#define QUEUE_H

template <class T>
class Queue
{
    T* arr;
    int count;
    int maxCap;
    int front;
    int rear;

public:

    Queue(int size = 100)
    {
        maxCap = size;
        count = 0;

        front = 0;
        rear = -1;

        arr = new T[maxCap];
    }

    void enqueue(T x)
    {
        if (count == maxCap)
            return;

        rear = (rear + 1) % maxCap;

        arr[rear] = x;

        count++;
    }

    void dequeue()
    {
        if (count == 0)
            return;

        front = (front + 1) % maxCap;

        count--;
    }

    T getFront()
    {
        if (count == 0)
            return T();

        return arr[front];
    }

    T getRear()
    {
        if (count == 0)
            return T();

        return arr[rear];
    }

    bool isEmpty()
    {
        return count == 0;
    }

    bool isFull()
    {
        return count == maxCap;
    }

    int getCount()
    {
        return count;
    }

    int getMaxCap()
    {
        return maxCap;
    }

    ~Queue()
    {
        delete[] arr;
    }
};



template <class T>
class Queue1
{
    T* arr;
    int count;
    int maxCap;
    int frontIndex;
    int rear;

public:

    Queue1(int size = 100)
    {
        maxCap = size;
        count = 0;
        frontIndex = 0;
        rear = -1;

        arr = new T[maxCap];
    }

    int size(){
        return count;
    }

    void push(T x)
    {
        if (count == maxCap)
            return;

        rear = (rear + 1) % maxCap;

        arr[rear] = x;
        count++;
    }

    void pop()
    {
        if (count == 0)
            return;

        frontIndex = (frontIndex + 1) % maxCap;
        count--;
    }

    T front()
    {
        if (count == 0)
            return T();

        return arr[frontIndex];
    }

    bool isEmpty()
    {
        return count == 0;
    }

    void popBack()
    {
        if (count == 0)
            return;

        if (count == 1)
        {
            count = 0;
            front = 0;
            rear = -1;
            return;
        }

        rear = (rear - 1 + maxCap) % maxCap;
        count--;
    }

    T top()
    {
        if (count == 0)
            return T();

        return arr[front];
    }

    T back()
    {
        if (count == 0)
            return T();

        return arr[rear];
    }

    bool isFull()
    {
        return count == maxCap;
    }

    int getCount()
    {
        return count;
    }

    int getMaxCap()
    {
        return maxCap;
    }

    ~Queue1()
    {
        delete[] arr;
    }
};



#endif
