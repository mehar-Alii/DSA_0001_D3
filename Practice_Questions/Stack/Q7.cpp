#include <iostream>
#include "stack.h"
using namespace std;

int main()
{
    int arr[] = {4, 5, 2, 10, 8};
    int n = 5;

    stack<int> s;
    int result[5];

    for (int i = n - 1; i >= 0; i--)
    {
        while (!s.empty() && s.top() <= arr[i])
        {
            s.pop();
        }

        if (s.empty())
            result[i] = -1;
        else
            result[i] = s.top();

        s.push(arr[i]);
    }

    for (int i = 0; i < n; i++)
    {
        cout << result[i] << " ";
    }

    return 0;
}