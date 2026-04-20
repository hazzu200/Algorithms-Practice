#include <vector>
#include <iostream>
#include <climits>
using namespace std;

long long maxSubarraySum(int& n , vector<long>& array){
    long long currSum = array[0];
    long long maxSum = array[0];
    int i = 1;
    while (i < n){
      currSum = max((long long)array[i], currSum + array[i]);
      maxSum = max(maxSum, currSum);

        i++;
     
     
        
    }
    return maxSum;
}


int main(){
    int n ;
    cin >> n ;
    vector<long> array(n, 0);
    for (int i = 0;  i< n ; i++){
        cin >> array[i] ;
    }

    cout << maxSubarraySum(n , array );

    return 0;
}