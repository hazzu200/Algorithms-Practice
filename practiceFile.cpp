#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <stack>




using namespace std;


int main(){

    int n , m;
    cin >> n >> m;

    
    vector<vector<int>> v(502, vector<int> (502));
    int dp[502][502] = {INT_MIN};
    vector<vector<bool>> isSafe(502, vector<bool> (502,false));

    for (int i = 0; i < n;i++){
        for (int j= 0; j < n; j++){
            cin >> v[i][j];
        }
    }
    for (int i = 0 ; i < m ; i++){
        int x , y, s;
        cin >> x >> y >> s;
        for (int k = max(1,x-s) ;  k < min(n , x+s) ; k++){
            for (int j = max(1,y-s); j < min(n , j+s) ; j++){
                isSafe[k][j] = true;
            }
        }
    }

    isSafe[0][1] = true;
    isSafe[1][0] = true;
    if (!isSafe[1][1]){
        cout << "NO" << endl;
        return 0;
    }
    dp[0][1] = 0;
    dp[1][0] = 0;

    for (int i = 1 ; i <= n ; i++){
        for (int j = 1; j<= ; j++){
            if (isSafe[i][j]){
                if (isSafe[i-1][j] && isSafe[i][j-1]){
                    dp[i][j]  = v[i][j] + max(dp[i-1][j], dp[i][j-1]);
                }else if(isSafe[i-1][j]){
                    dp[i][j] = v[i][j] + dp[i-1][j];
                }else if (isSafe[i][j-1]){
                    dp[i][j] = v[i][j] + dp[i][j-1];
                }
            }
        }
    }
    if (dp[n][n] == INT_MIN){
        cout << "NO" << endl;
        return 0;
    }else{
        cout << "YES" << endl;
        cout << dp[n][n] <<endl;
        return 0;
    }
    return 0;

}