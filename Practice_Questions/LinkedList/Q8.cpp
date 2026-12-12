
#include <iostream>
#include "myLinkedList.h"
using namespace std;

int main()
{
    myLinkedList<int> list, unique;

    list.insertAtLast(10);
    list.insertAtLast(20);
    list.insertAtLast(10);
    list.insertAtLast(30);
    list.insertAtLast(20);
    list.insertAtLast(40);

    int size = list.getSize();

    for (int i = 1; i <= size; i++)
    {
        int x = list.peek(i);

        bool found = false;

        for (int j = 1; j <= unique.getSize(); j++)
        {
            if (unique.peek(j) == x)
            {
                found = true;
                break;
            }
        }

        if (!found)
            unique.insertAtLast(x);
    }

    cout << "Without Duplicates: ";
    unique.display();

    return 0;
}
