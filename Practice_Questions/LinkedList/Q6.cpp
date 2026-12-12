
#include <iostream>
#include "myLinkedList.h"
using namespace std;

int main()
{
    myLinkedList<int> list;

    list.insertAtLast(10);
    list.insertAtLast(20);
    list.insertAtLast(20);
    list.insertAtLast(10);

    int size = list.getSize();

    bool palindrome = true;

    for (int i = 1; i <= size / 2; i++)
    {
        if (list.peek(i) != list.peek(size - i + 1))
        {
            palindrome = false;
            break;
        }
    }

    if (palindrome)
        cout << "Palindrome";
    else
        cout << "Not Palindrome";

    return 0;
}
