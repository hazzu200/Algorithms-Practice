#include <vector>
#include <iostream>

using namespace std;
const int MOD = 1e9 + 7;
const int INV_MOD = 500000004;
int twoSets( int n , long targetSum, vector<int>& dp){
    for (int i = 1; i <= n; i++)
    {
        /* code */
        for (int j = targetSum; j >= i ; j--)
        {
            /* code */
            dp[j]= (dp[j] + dp[j-i]) % MOD; 
        }
        
    }
    return  (1LL * dp[targetSum] * INV_MOD) % MOD ;
}

int main(){
    int n ;
    cin >> n;
    long  targetSum = (n*(n+1))/2;
  
    if (targetSum % 2 != 0 )
    {
        /* code */
        cout << 0 << endl;
        return 0;
    }

    targetSum = targetSum/2;
    vector<int> dp (targetSum+1, 0);
    dp[0] = 1;
    cout << twoSets(n , targetSum, dp);

    return 0;
  
    
}