#include <iostream>
#include <stack>
using namespace std;

class SpecialStack
{
    stack<int> s;
    stack<int> minStack;

public:

    void push(int x)
    {
        s.push(x);

        if (minStack.empty() || x <= minStack.top())
            minStack.push(x);
    }

    void pop()
    {
        if (s.empty())
            return;

        if (s.top() == minStack.top())
            minStack.pop();

        s.pop();
    }

    int top()
    {
        return s.top();
    }

    int getMinimum()
    {
        return minStack.top();
    }
};

int main()
{
    SpecialStack s;

    s.push(10);
    s.push(5);
    s.push(20);
    s.push(2);

    cout << "Minimum: " << s.getMinimum() << endl;

    s.pop();

    cout << "Minimum: " << s.getMinimum();

    return 0;
}