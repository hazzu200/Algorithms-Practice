#include <iostream>
using namespace std;

int arr[] = {5, 3, 17, 10, 84, 19, 6, 22, 9};
int arrLength = sizeof(arr) / sizeof(arr[0]);
int heapSize = arrLength;

void minHeapify(int i) {
    int l = 2*i + 1;  // Left child index for 0-based indexing
    int r = 2*i + 2;  // Right child index for 0-based indexing
    int smallest = i;

    if (l < heapSize && arr[l] < arr[smallest]) {
        smallest = l;
    }
    if (r < heapSize && arr[r] < arr[smallest]) {
        smallest = r;
    }
    if (smallest != i) {
        swap(arr[i], arr[smallest]);
        minHeapify(smallest);  // Recursively heapify the affected subtree
    }
}

int main() {
    // Building the min heap by calling minHeapify for each non-leaf node
    for (int i = arrLength / 2 - 1; i >= 0; i--) {
        minHeapify(i);
    }

    // Output the min-heap array
    cout << "Min heap array:\n";
    for (int i = 0; i < arrLength; i++) {
        cout << arr[i] << ", ";
    }
    cout << endl;

    return 0;
}
