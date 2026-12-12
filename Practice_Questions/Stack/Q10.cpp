#include <iostream>
#include "stack.h"
using namespace std;

int main()
{
    stack<int> s, temp;

    s.push(10);
    s.push(20);
    s.push(30);
    s.push(40);

    while (!s.empty())
    {
        temp.push(s.top());
        s.pop();
    }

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