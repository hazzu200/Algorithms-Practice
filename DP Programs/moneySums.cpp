#include <iostream>
#include <vector>
using namespace std;

void noOfCoins(int n, vector<int>& coins, vector<bool>& dp, int maxSum) {
    dp[0] = true;
    int count = 0;

    for (int i = 0; i < n; i++) {
        for (int j = maxSum; j >= coins[i]; j--) {
            if (dp[j - coins[i]] && !dp[j]) {
                dp[j] = true;
                count++;
            }
        }
    }

    cout << count << endl;
    for (int k = 1; k <= maxSum; k++) {
        if (dp[k]) cout << k << " ";
    }
    cout << endl;
}

int main() {
    int n;
    cin >> n;
    
    vector<int> coins(n);
    int maxSum = 0;
    
    for (int i = 0; i < n; i++) {
        cin >> coins[i];
        maxSum += coins[i];
    }

    vector<bool> dp(maxSum + 1, false);

    noOfCoins(n, coins, dp, maxSum);
    return 0;
}
