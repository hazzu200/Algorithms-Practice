#include <iostream>
#include <vector>

using namespace std;

long long maxScorePlayer1(int n, vector<long long>& a, vector<vector<long long>>& dp) {
    for (int i = 0; i < n; i++) {
        dp[i][i] = a[i];  // Base case
    }

    for (int len = 2; len <= n; len++) {
        for (int l = 0; l <= n - len; l++) {
            int r = l + len - 1;
            dp[l][r] = max(
                a[l] - dp[l+1][r],
                a[r] - dp[l][r-1]
            );
        }
    }

    return dp[0][n-1];
}

int main() {
    int n;
    cin >> n;

    vector<long long> a(n);
    long long sum = 0;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        sum += a[i];
    }

    vector<vector<long long>> dp(n, vector<long long>(n, 0));

    long long diff = maxScorePlayer1(n, a, dp);
    long long player1 = (sum + diff) / 2;

    cout << player1 << endl;

    return 0;
}
