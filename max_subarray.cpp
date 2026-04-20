#include <iostream>
#include <climits>
using namespace std;

struct SubarrayResult {
    int low;
    int high;
    int sum;
};

SubarrayResult findMaxCrossingSubarray(int arr[], int low, int mid, int high) {
    int leftSum = INT_MIN, sum = 0;
    int maxLeft = mid;

    for (int i = mid; i >= low; i--) {
        sum += arr[i];
        if (sum > leftSum) {
            leftSum = sum;
            maxLeft = i;
        }
    }

    int rightSum = INT_MIN;
    int maxRight = mid + 1;
    sum = 0; // Important fix

    for (int j = mid + 1; j <= high; j++) {
        sum += arr[j];
        if (sum > rightSum) {
            rightSum = sum;
            maxRight = j;
        }
    }

    return {maxLeft, maxRight, leftSum + rightSum};
}

SubarrayResult findMaxSubarray(int arr[], int low, int high) {
    if (low == high) {
        return {low, high, arr[low]};
    }

    int mid = (high + low) / 2;
    SubarrayResult left = findMaxSubarray(arr, low, mid);
    SubarrayResult right = findMaxSubarray(arr, mid + 1, high);
    SubarrayResult cross = findMaxCrossingSubarray(arr, low, mid, high);

    if (left.sum >= right.sum && left.sum >= cross.sum) {
        return left;
    } else if (right.sum >= left.sum && right.sum >= cross.sum) {
        return right;
    } else {
        return cross;
    }
}

int main() {
    int array[] = {13, -3, -25, 20, -3, -16, -23, 18,
                   20, -7, 12, -5, -22, 15, -4, 7};
    int n = sizeof(array) / sizeof(array[0]);

    SubarrayResult result = findMaxSubarray(array, 0, n - 1);

    cout << "Max subarray from index " << result.low << " to " << result.high
         << " with sum = " << result.sum << endl;

    cout << "Elements: ";
    for (int i = result.low; i <= result.high; i++) {
        cout << array[i] << " ";
    }
    cout << endl;

    return 0;
}
