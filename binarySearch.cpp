#include <iostream>
using namespace std;

int arr[] = {25, 17, 93, 2, 44, 11, 78, 6, 31, 59};

int arrLength = sizeof(arr) / sizeof(arr[0]);
int target = 44;

int heapSize = arrLength.size();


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

int binarySearch(int high, int low, int k){
    if (low > high){
        cout << "Not Found " << endl;
        return -1;
    }
    int midPoint = low + (high-low)/2;

    if (arr[midPoint] == k){
        cout << "Found at index:  " << midPoint << endl; 
        return 0;
    }else if( arr[midPoint] < k ){
        binarySearch(high, midPoint +1, k );
    }
    else if(arr[midPoint] > k){
        binarySearch(midPoint-1, low, k);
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
    binarySearch(arrLength-1, 0,target );
    cout << "Sorted array (ascending):\n";
    for (int i = 0; i < arrLength; i++)
    {
        cout << arr[i] << ", ";
    }
    cout << endl;

    return 0;
}
