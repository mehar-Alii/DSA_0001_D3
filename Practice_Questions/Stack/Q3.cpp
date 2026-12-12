#include <iostream>
#include"stack.h"
using namespace std;

int main()
{
    stack<int> s, temp;

    s.push(4);
    s.push(1);
    s.push(3);
    s.push(2);

    while (!s.empty())
    {
        int x = s.top();
        s.pop();

        while (!temp.empty() && temp.top() > x)
        {
            s.push(temp.top());
            temp.pop();
        }

        temp.push(x);
    }

    // Move sorted elements back
    while (!temp.empty())
    {
        s.push(temp.top());
        temp.pop();
    }

    while (!s.empty())
    {
        cout << s.top() << " ";
        s.pop();
    }

    return 0;
}