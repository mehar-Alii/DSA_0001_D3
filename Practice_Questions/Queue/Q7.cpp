#include <iostream>
#include "Queue.h"
#include "stack.h"
using namespace std;

int main()
{
    Queue1<int> q;
    Stack<int> s;

    q.push(5);
    q.push(1);
    q.push(2);
    q.push(4);
    q.push(3);

    int n = q.size();
    int expected = 1;

    for (int i = 0; i < n; i++)
    {
        int x = q.front();
        q.pop();

        if (x == expected)
        {
            expected++;
        }
        else
        {
            s.push(x);
        }

        while (!s.empty() && s.top() == expected)
        {
            s.pop();
            expected++;
        }
    }

    if (expected == n + 1)
        cout << "Can be sorted";
    else
        cout << "Cannot be sorted";

    return 0;
}