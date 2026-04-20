#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1e9 + 7;

int diceCombinations(int n) {
    vector<int> dp(n + 1, 0);
    dp[0] = 1;  // Base case: 1 way to make sum 0

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= 6; j++) {
            if (i - j >= 0) {
                dp[i] = (dp[i] + dp[i - j]) % MOD;
            }
        }
    }

    return dp[n];
}

int main() {
    int n;
    cin >> n;  // ✅ Now input works correctly
    cout << diceCombinations(n) << endl;
    return 0;
}
