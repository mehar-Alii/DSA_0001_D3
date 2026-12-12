
#include <iostream>
#include "myLinkedList.h"
using namespace std;

int main()
{
    myLinkedList<int> list, rev;

    list.insertAtLast(10);
    list.insertAtLast(20);
    list.insertAtLast(30);
    list.insertAtLast(40);

    while (!list.isEmpty())
    {
        int x = list.removeFromFirst();
        rev.insertAtFirst(x);
    }

    cout << "Reversed List: ";
    rev.display();

    return 0;
}
