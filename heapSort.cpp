#include <iostream>
using namespace std;

int arr[] = {5, 2, 25, 7, 17, 20, 80, 4};
int arrLength = sizeof(arr) / sizeof(arr[0]);
int heapSize = arrLength;

void maxHeapify(int i)
{
    int l = 2 * i;
    int r = 2 * i + 1;
    int largest;

    if (l <= heapSize && arr[l - 1] > arr[i - 1])
    {
        largest = l;
    }
    else
    {
        largest = i;
    }
    if (r <= heapSize && arr[r - 1] > arr[largest - 1])
    {
        largest = r;
    }
    if (largest != i)
    {
        swap(arr[i - 1], arr[largest - 1]);
        maxHeapify(largest);
    }
}

void buildMaxHeap()
{
    for (int i = arrLength / 2; i >= 1; i--)
    {
        maxHeapify(i);
    }
}

void heapSort()
{
    buildMaxHeap();
    for (int i = arrLength; i >= 2; i--)
    {
        swap(arr[0], arr[i - 1]);
        heapSize--;
        maxHeapify(1);
    }
}

int main()
{
    heapSort(); //  SORT the array

    cout << "Sorted array (ascending):\n";
    for (int i = 0; i < arrLength; i++)
    {
        cout << arr[i] << ", ";
    }
    cout << endl;

    return 0;
}
