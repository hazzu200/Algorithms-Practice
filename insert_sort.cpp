#include <iostream>
using namespace std;


void insertSort(int array[], int n){

    for ( int i = 1; i < n ; i++)
    {   
        int key = array[i];
        int j = i-1;
        while (j >= 0 && array[j] > key)
        {
            /* code */
            array[j+1] =  array[j];
            j = j-1;

        }
        array[j+1] = key;
        
    }
    for (int i = 0; i < n ; i++){
        cout << array[i] << " " ;
    }
}
int main(){
    int arr[] = {5,2,4,6,1,3};
    int n = sizeof(arr) / sizeof(arr[0]);
    insertSort(arr, n);

   


    return 0;
}