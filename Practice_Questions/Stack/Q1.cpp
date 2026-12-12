#include <iostream>
using namespace std;

class TwoStacks
{
    int arr[10];
    int top1, top2;

public:
    TwoStacks()
    {
        top1 = -1;
        top2 = 10;
    }

    void push1(int x)
    {
        if (top1 + 1 == top2)
        {
            cout << "Overflow\n";
            return;
        }

        arr[++top1] = x;
    }

    void push2(int x)
    {
        if (top1 + 1 == top2)
        {
            cout << "Overflow\n";
            return;
        }

        arr[--top2] = x;
    }

    void pop1()
    {
        if (top1 == -1)
            cout << "Stack 1 is empty\n";
        else
            cout << "Removed: " << arr[top1--] << endl;
    }

    void pop2()
    {
        if (top2 == 10)
            cout << "Stack 2 is empty\n";
        else
            cout << "Removed: " << arr[top2++] << endl;
    }
};

int main()
{
    TwoStacks s;

    s.push1(10);
    s.push1(20);

    s.push2(50);
    s.push2(60);

    s.pop1();
    s.pop2();

    return 0;
}