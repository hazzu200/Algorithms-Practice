#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(){

    int n =  7;
    vector<int> shoots = {15 ,8, 10, 20, 17, 13, 5};

    sort(shoots.begin(), shoots.end());
    int maxDiff = shoots[n-1] - shoots[0];
    vector<vector<int>>dp (n, vector<int> (maxDiff+1, 0 ));
    int ans = 0;
    for (int i = 0; i < n; i++){
        for (int j= i+1; j < n; j++){
            int diff = shoots[j] - shoots[i];
            dp[j][diff] = max(dp[j][diff], (dp[i][diff] ? dp[i][diff] + 1 : 2));
            ans = max(ans, dp[j][diff]);
        }
    }
    cout << ans << endl;
    return 0;
}