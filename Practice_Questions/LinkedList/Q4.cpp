
#include <iostream>
#include "myLinkedList.h"
using namespace std;

int main()
{
    myLinkedList<int> a, b, result;

    a.insertAtLast(10);
    a.insertAtLast(30);
    a.insertAtLast(50);

    b.insertAtLast(20);
    b.insertAtLast(40);
    b.insertAtLast(60);

    int i = 1, j = 1;

    int n1 = a.getSize();
    int n2 = b.getSize();

    while (i <= n1 && j <= n2)
    {
        if (a.peek(i) <= b.peek(j))
        {
            result.insertAtLast(a.peek(i));
            i++;
        }
        else
        {
            result.insertAtLast(b.peek(j));
            j++;
        }
    }

    while (i <= n1)
    {
        result.insertAtLast(a.peek(i));
        i++;
    }

    while (j <= n2)
    {
        result.insertAtLast(b.peek(j));
        j++;
    }

    cout << "Merged List: ";
    result.display();

    return 0;
}
