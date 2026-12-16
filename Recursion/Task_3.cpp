// Task 3: Find Maximum Element using Recursion
#include <iostream>
using namespace std;

int findMaximum(int arr[], int size) {
    if (size == 1)                 // Base case
        return arr[0];

    int maximumOfRest = findMaximum(arr, size - 1);

    if (arr[size - 1] > maximumOfRest)
        return arr[size - 1];

    return maximumOfRest;
}

int main() {
    int arr[] = {12, 5, 18, 7, 3};
    int size = sizeof(arr) / sizeof(arr[0]);

    cout << "Maximum element: " << findMaximum(arr, size) << endl;
    return 0;
}
