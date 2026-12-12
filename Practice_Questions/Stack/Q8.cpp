#include <iostream>
using namespace std;

class MyStack
{
    int arr[100];
    int top;

public:

    MyStack()
    {
        top = -1;
    }

    void push(int x)
    {
        arr[++top] = x;
    }

    void deleteMiddle()
    {
        if (top == -1)
            return;

        int middle = top / 2;

        for (int i = middle; i < top; i++)
        {
            arr[i] = arr[i + 1];
        }

        top--;
    }

    void display()
    {
        for (int i = top; i >= 0; i--)
        {
            cout << arr[i] << " ";
        }
    }
};

int main()
{
    MyStack s;

    s.push(10);
    s.push(20);
    s.push(30);
    s.push(40);
    s.push(50);

    s.deleteMiddle();

    s.display();

    return 0;
}