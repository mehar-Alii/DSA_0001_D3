
#include <iostream>
#include "Stack.h"
using namespace std;

int main()
{
    Stack s(100);

    string str = "{[()]}";

    for (int i = 0; i < str.length(); i++)
    {
        if (str[i] == '(' || str[i] == '{' || str[i] == '[')
        {
            s.push(str[i]);
        }
        else if (str[i] == ')' || str[i] == '}' || str[i] == ']')
        {
            if (s.isEmpty())
            {
                cout << "Not Balanced";
                return 0;
            }

            char ch = s.top();

            if ((str[i] == ')' && ch == '(') ||
                (str[i] == '}' && ch == '{') ||
                (str[i] == ']' && ch == '['))
            {
                s.pop();
            }
            else
            {
                cout << "Not Balanced";
                return 0;
            }
        }
    }

    if (s.isEmpty())
        cout << "Balanced";
    else
        cout << "Not Balanced";

    return 0;
}
