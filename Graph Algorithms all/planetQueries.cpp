#include <bits/stdc++.h>
using namespace std;

const int LOG = 30; // 2^30 > 1e9

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> t(n + 1);
    for (int i = 1; i <= n; i++) cin >> t[i];

    // Preprocessing: binary lifting table
    vector<vector<int>> up(n + 1, vector<int>(LOG));
    for (int i = 1; i <= n; i++) up[i][0] = t[i];
    for (int j = 1; j < LOG; j++) {
        for (int i = 1; i <= n; i++) {
            up[i][j] = up[up[i][j - 1]][j - 1];
        }
    }

    // Answer queries
    while (q--) {
        long long k;
        int x;
        cin >> x >> k;
        for (int j = 0; j < LOG; j++) {
            if (k & (1LL << j)) x = up[x][j];
        }
        cout << x << "\n";
    }

    return 0;
}