#include <iostream>
using namespace std;

class CircularQueue
{
    int arr[5];
    int front, rear;
    int size;

public:

    CircularQueue()
    {
        front = -1;
        rear = -1;
        size = 5;
    }

    void enqueue(int x)
    {
        if ((rear + 1) % size == front)
        {
            cout << "Queue is full\n";
            return;
        }

        if (front == -1)
            front = 0;

        rear = (rear + 1) % size;

        arr[rear] = x;
    }

    void dequeue()
    {
        if (front == -1)
        {
            cout << "Queue is empty\n";
            return;
        }

        cout << "Removed: " << arr[front] << endl;

        if (front == rear)
        {
            front = -1;
            rear = -1;
        }
        else
        {
            front = (front + 1) % size;
        }
    }

    void display()
    {
        if (front == -1)
        {
            cout << "Empty";
            return;
        }

        int i = front;

        while (true)
        {
            cout << arr[i] << " ";

            if (i == rear)
                break;

            i = (i + 1) % size;
        }
    }
};

int main()
{
    CircularQueue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    q.display();

    q.dequeue();

    return 0;
}