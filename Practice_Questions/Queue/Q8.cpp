
#include <iostream>
#include "Queue.h"
using namespace std;

int main()
{
    int arr[] = {1, 3, -1, -3, 5, 3, 6, 7};

    int n = 8;
    int k = 3;

    Queue1<int> dq(n);

    for (int i = 0; i < n; i++)
    {
        // Remove elements outside the window
        while (!dq.isEmpty() && dq.top() <= i - k)
        {
            dq.pop();
        }

        // Remove smaller elements from rear
        while (!dq.isEmpty() && arr[dq.back()] <= arr[i])
        {
            dq.popBack();
        }

        // Insert current index
        dq.push(i);

        // Print maximum of current window
        if (i >= k - 1)
        {
            cout << arr[dq.top()] << " ";
        }
    }

    return 0;
}
