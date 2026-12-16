// Task 1: Sum of Array Elements using Recursion
#include <iostream>
using namespace std;

int sumArray(int arr[], int size) {
    if (size == 0)                 // Base case
        return 0;

    return arr[size - 1] + sumArray(arr, size - 1); // Recursive case
}

int main() {
    int arr[] = {2, 4, 6, 8, 10};
    int size = sizeof(arr) / sizeof(arr[0]);

    cout << "Sum = " << sumArray(arr, size) << endl;
    return 0;
}
