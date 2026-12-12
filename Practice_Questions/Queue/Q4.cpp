#include <iostream>
#include "Queue.h"
#include "Stack.h"
using namespace std;

int main()
{
    Queue1<int> q;
    Stack<int> s;

    q.push(10);
    q.push(20);
    q.push(30);
    q.push(40);
    q.push(50);

    int k = 3;
    int n = q.size();

    for (int i = 0; i < k; i++)
    {
        s.push(q.front());
        q.pop();
    }

    while (!s.isEmpty())
    {
        q.push(s.top());
        s.pop();
    }

    for (int i = 0; i < n - k; i++)
    {
        q.push(q.front());
        q.pop();
    }

    while (!q.isEmpty())
    {
        cout << q.front() << " ";
        q.pop();
    }

    return 0;
}