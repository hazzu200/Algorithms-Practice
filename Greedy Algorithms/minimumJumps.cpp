#include <iostream>
#include <vector>

using namespace std;



int minJumps(int n , vector<int>& arr){

   

    int minJumps = 1;
    int maxReach = arr[0];
    int steps  = arr[0];
   
    for (int i = 1; i < n; i++)
    {
        /* code */
        if (i == n-1) return minJumps;
        maxReach = max(maxReach, i+arr[i]);
        steps--;

        if (steps == 0)
        {
            /* code */
            minJumps ++ ;
            steps = maxReach -i;
        }
        
    }
    
    
    
    
}


int main(){
    vector<int> arr = {1, 3, 5, 8, 9, 2, 6, 7, 6, 8, 9};
    int n = arr.size();
    
    cout << minJumps(n, arr);
    
}