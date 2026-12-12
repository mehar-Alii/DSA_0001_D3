
#include <iostream>
#include "myLinkedList.h"
using namespace std;

int main()
{
    myLinkedList<int> list;

    list.insertAtLast(10);
    list.insertAtLast(20);
    list.insertAtLast(30);
    list.insertAtLast(40);
    list.insertAtLast(50);

    int size = list.getSize();

    int middle = (size / 2) + 1;

    cout << "Middle Element: " << list.peek(middle);

    return 0;
}
