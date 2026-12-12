#include <iostream>
#include "stack.h"
using namespace std;

int main()
{
    string str = "madam";

    stack<char> s;

    for (int i = 0; i < str.length(); i++)
    {
        s.push(str[i]);
    }

    bool palindrome = true;

    for (int i = 0; i < str.length(); i++)
    {
        if (str[i] != s.top())
        {
            palindrome = false;
            break;
        }

        s.pop();
    }

    if (palindrome)
        cout << "Palindrome";
    else
        cout << "Not Palindrome";

    return 0;
}