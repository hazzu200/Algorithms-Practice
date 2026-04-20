#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

int minGondolas(int& n , int& maxWeight, vector<int>& weight){
    int left = 0;
    int right = n-1;
    int number= 0;

    while (left <= right){
        if(weight[left] + weight[right] <= maxWeight){
            number++;
            left++;
            right--;
        }else{
            right--;
            number++;
        }
    }
    return number;
    
}

int main(){

    int n ; 
    int maxWeight; 

    cin >> n >> maxWeight;

    vector<int> weight(n, 0);

    for (int i = 0; i < n ; i++){
        cin >> weight[i];

    }
    sort(weight.begin(), weight.end());
    cout << minGondolas(n , maxWeight, weight );
    return 0;
}
