// Task 7: Magic Number using Recursion (Bonus)
#include <iostream>
using namespace std;

// Returns the index of the largest value, ignoring skipIndex.
int largestIndex(int arr[], int size, int index, int skipIndex, int bestIndex) {
    if (index == size)
        return bestIndex;

    if (index != skipIndex &&
        (bestIndex == -1 || arr[index] > arr[bestIndex]))
        bestIndex = index;

    return largestIndex(arr, size, index + 1, skipIndex, bestIndex);
}

// Recursively checks whether a subset of the available values sums to target.
bool subsetSum(int arr[], int size, int index, int skipIndex, int target) {
    if (target == 0)
        return true;
    if (index == size || target < 0)
        return false;

    if (index == skipIndex)
        return subsetSum(arr, size, index + 1, skipIndex, target);

    // Either include this element or skip it.
    return subsetSum(arr, size, index + 1, skipIndex, target - arr[index]) ||
           subsetSum(arr, size, index + 1, skipIndex, target);
}

int findMagicNumber(int arr[], int size, int skipIndex = -1) {
    int maxIndex = largestIndex(arr, size, 0, skipIndex, -1);

    if (maxIndex == -1)
        return -1;

    if (subsetSum(arr, size, 0, maxIndex, arr[maxIndex]))
        return arr[maxIndex];

    // Exclude this largest element and try the next largest.
    return findMagicNumber(arr, size, maxIndex);
}

int main() {
    int arr[] = {2, 3, 5, 8, 13};
    int size = sizeof(arr) / sizeof(arr[0]);

    cout << "Magic number: " << findMagicNumber(arr, size) << endl;
    return 0;
}
