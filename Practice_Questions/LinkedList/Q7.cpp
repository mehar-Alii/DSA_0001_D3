
#include <iostream>
#include "myLinkedList.h"
#include "Stack.h"
using namespace std;

int main()
{
    myLinkedList<int> a, b, result;

    a.insertAtLast(1);
    a.insertAtLast(2);
    a.insertAtLast(3);

    b.insertAtLast(4);
    b.insertAtLast(5);
    b.insertAtLast(6);

    Stack<int> s1, s2;

    for (int i = 1; i <= a.getSize(); i++)
        s1.push(a.peek(i));

    for (int i = 1; i <= b.getSize(); i++)
        s2.push(b.peek(i));

    int carry = 0;

    while (!s1.isEmpty() || !s2.isEmpty() || carry != 0)
    {
        int sum = carry;

        if (!s1.isEmpty())
        {
            sum += s1.top();
            s1.pop();
        }

        if (!s2.isEmpty())
        {
            sum += s2.top();
            s2.pop();
        }

        carry = sum / 10;

        result.insertAtFirst(sum % 10);
    }

    cout << "Sum: ";
    result.display();

    return 0;
}
