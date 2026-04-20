#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int noOfEdits(string a, string b) {
    int n = a.size();
    int m = b.size();

    // Create DP table with size (n+1) x (m+1)
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    // Base cases: converting empty string to non-empty string and vice versa
    for (int i = 0; i <= n; i++) dp[i][0] = i; // delete all characters of a
    for (int j = 0; j <= m; j++) dp[0][j] = j; // insert all characters of b

    // Fill DP table
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1]; // no operation needed
            } else {
                dp[i][j] = 1 + min({
                    dp[i - 1][j],     // delete from a
                    dp[i][j - 1],     // insert into a
                    dp[i - 1][j - 1]  // replace in a
                });
            }
        }
    }

    return dp[n][m]; // final answer is in bottom-right corner
}

int main() {
    string a, b;
    cin >> a >> b;

    cout << noOfEdits(a, b) << endl;
    return 0;
}
