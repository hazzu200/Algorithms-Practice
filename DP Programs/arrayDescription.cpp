#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

int solution(int n , int upperLimit, vector<int>& arr, vector<vector<long long>>& dp) {
    // Base case for position 0
    if (arr[0] == 0) {
        for (int k = 1; k <= upperLimit; k++) {
            dp[0][k] = 1;
        }
    } else {
        dp[0][arr[0]] = 1;
    }

    // Build dp table
    for (int i = 1; i < n; i++) {
        if (arr[i] == 0) {
            for (int j = 1; j <= upperLimit; j++) {
                long long temp = 0;
                if (j > 1) temp += dp[i-1][j-1];
                temp += dp[i-1][j];
                if (j < upperLimit) temp += dp[i-1][j+1];

                dp[i][j] = temp % MOD;
            }
        } else {
            int val = arr[i];
            long long temp = 0;
            if (val > 1) temp += dp[i-1][val-1];
            temp += dp[i-1][val];
            if (val < upperLimit) temp += dp[i-1][val+1];

            dp[i][val] = temp % MOD;
        }
    }

    // Add up all ways to end the array with any value
    long long result = 0;
    for (int a = 1; a <= upperLimit; a++) {
        result = (result + dp[n-1][a]) % MOD;
    }

    return (int)result;
}

int main() {
    int n, upperLimit;
    cin >> n >> upperLimit;

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    vector<vector<long long>> dp(n, vector<long long>(upperLimit + 1, 0));
    cout << solution(n, upperLimit, arr, dp) << endl;

    return 0;
}
