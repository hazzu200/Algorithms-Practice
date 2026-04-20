#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1e9 + 7;

int minimumCoins(int sum, int n, vector<int> coins, vector<int>& dp)
{
    for (int j = 0; j < n; j++) {             // Loop over coins first
        for (int i = coins[j]; i <= sum; i++) { // Then loop over sums
            dp[i] = (dp[i] + dp[i - coins[j]]) % MOD;
        }
    }
    return dp[sum];
}

int main()
{
    int n, sum;
    cin >> n >> sum;

    vector<int> coins(n);
    for (int k = 0; k < n; k++) {
        cin >> coins[k];
    }

    vector<int> dp(sum + 1, 0);
    dp[0] = 1;  // There's 1 way to make sum 0 — use no coins

    cout << minimumCoins(sum, n, coins, dp) << endl;
}
