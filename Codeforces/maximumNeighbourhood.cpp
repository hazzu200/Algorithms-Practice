#include <bits/stdc++.h>
using namespace std;


void solve(){

    int n;
    cin >> n;
    int counter = 1;
    vector<vector<int>> grid(n, vector<int> (n,0));
    for (int i = 0; i < n;i++){
        for (int j = 0; j<n; j++){
            grid[i][j] = counter;
            counter++;
        }
    }
    long long maxSum = 0;
    for (int i = 0; i<n;i++){
        for (int j = 0; j < n;j++){
            long long currSum = 0;
            int x1 = i-1;
            int x2 = i+1;
            int y1 = j-1;
            int y2 = j+1;
            currSum += grid[i][j];
            if (x1 >= 0){
                currSum+=grid[x1][j];
            }
            if (x2 < n){
                currSum+=grid[x2][j];
            }
            if (y1 >= 0){
                currSum+=grid[i][y1];
            }
            if (y2 < n){
                currSum+=grid[i][y2];
            }
            maxSum = max(maxSum, currSum);

        }
    }
    cout << maxSum << "\n";
}
int main(){
    int t;
    cin >> t;
    while (t--){
         solve();
    }
   
}