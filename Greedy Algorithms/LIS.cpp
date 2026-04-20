// LONGEST INCREASING SUBSEQUENCE LENGTH PROBLEM USING GREEDY AND BINARY SEARCH 
#include <vector>
#include <iostream>

using namespace std;

int binarySearch( vector<int>& ends , int x){
    int low = 0;
    int high = ends.size() - 1;
    while (low <= high){
        int mid = low + (high-low)/2;
        if (ends[mid] >= x){
            high = mid -1;
        }else if (ends[mid] < x  ){
            low = mid+1;
        }
      
    }
    return low;
}


int LIS(vector<int>& arr , int& n ){
    vector<int> ends;
    ends.push_back(arr[0]);
    for (int i = 1; i < n; i++){
        int index = binarySearch(ends, arr[i]);
        if(index == ends.size()){
            ends.push_back(arr[i]);
        }else{
            ends[index] = arr[i];
        }
    }
    return ends.size();
}

int main(){
    int n ;
    cin >> n;

    vector<int> arr (n);
    for (int i = 0;  i < n; i++){
        cin >> arr[i];
    }

    cout << LIS(arr, n ) << endl;
    return 0;
}