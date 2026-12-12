#include <iostream>
#include "stack.h"
using namespace std;

class MyQueue
{
    Stack<int> s1, s2;

public:

    void enqueue(int x)
    {
        s1.push(x);
    }

    void dequeue()
    {
        if (s1.isEmpty() && s2.isEmpty())
        {
            cout << "Queue is isEmpty\n";
            return;
        }

        if (s2.isEmpty())
        {
            while (!s1.isEmpty())
            {
                s2.push(s1.top());
                s1.pop();
            }
        }

        cout << "Removed: " << s2.top() << endl;
        s2.pop();
    }
};

int main()
{
    MyQueue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    q.dequeue();
    q.dequeue();

    return 0;
}