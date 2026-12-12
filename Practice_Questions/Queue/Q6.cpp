#include <iostream>
using namespace std;

class PriorityQueue
{
    int arr[100];
    int count;

public:

    PriorityQueue()
    {
        count = 0;
    }

    void enqueue(int x)
    {
        if (count == 100)
            return;

        arr[count] = x;
        count++;
    }

    void dequeue()
    {
        if (count == 0)
        {
            cout << "Empty\n";
            return;
        }

        int minIndex = 0;

        for (int i = 1; i < count; i++)
        {
            if (arr[i] < arr[minIndex])
                minIndex = i;
        }

        cout << "Removed: " << arr[minIndex] << endl;

        for (int i = minIndex; i < count - 1; i++)
        {
            arr[i] = arr[i + 1];
        }

        count--;
    }

    void display()
    {
        for (int i = 0; i < count; i++)
            cout << arr[i] << " ";
    }
};

int main()
{
    PriorityQueue q;

    q.enqueue(30);
    q.enqueue(10);
    q.enqueue(20);

    q.dequeue();
    q.display();

    return 0;
}