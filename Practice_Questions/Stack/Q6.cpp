#include <iostream>
#include "Queue.h"
using namespace std;

class MyStack
{
    Queue1<int> q1, q2;

public:

    void push(int x)
    {
        q2.push(x);

        while (!q1.isEmpty())
        {
            q2.push(q1.front());
            q1.pop();
        }

        swap(q1, q2);
    }

    void pop()
    {
        if (q1.isEmpty())
            cout << "Stack is isEmpty\n";
        else
        {
            cout << "Removed: " << q1.front() << endl;
            q1.pop();
        }
    }

    void top()
    {
        if (!q1.isEmpty())
            cout << "Top: " << q1.front() << endl;
    }
};

int main()
{
    MyStack s;

    s.push(10);
    s.push(20);
    s.push(30);

    s.top();
    s.pop();
    s.top();

    return 0;
}