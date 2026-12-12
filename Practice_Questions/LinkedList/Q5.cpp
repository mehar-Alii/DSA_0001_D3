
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

    int n = 2;

    int size = list.getSize();

    if (n <= 0 || n > size)
    {
        cout << "Invalid N";
        return 0;
    }

    int position = size - n + 1;

    list.get(position);

    cout << "Updated List: ";
    list.display();

    return 0;
}
