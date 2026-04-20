#include <iostream>

using namespace std;
int arr[] = {5, 3, 17, 10,84, 19, 6, 22, 9};
int arrLength = sizeof(arr) / sizeof(arr[0]);
int heapSize = arrLength;
void maxHeapify( int i ){
    int l = 2*i;
    int r  = 2*i +1;
    int largest ;

    if (l <= heapSize && arr[l-1] > arr[i-1])
    {
        /* code */
     
        largest = l;
    }else{
        largest = i;
    }
    if (r <=  heapSize && arr[r-1] > arr[largest-1]){
        largest = r;
    }
    if (largest != i){
        swap(arr[i-1], arr[largest-1]);
        maxHeapify(largest);
    }
    
}



int main(){
   

    for (int i = arrLength/2; i >= 1; i--)
    {
        /* code */
        maxHeapify(i);
    }

    cout << "Max heap array :\n";

    for (int i = 0; i <= arrLength-1; i++)
    {
        /* code */
        cout << arr[i] << ", ";
    }
    
    cout << endl;
    

}