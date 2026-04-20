#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    vector<vector<int>> freq(n+1);
    for (int i = 0; i < n; i++) {
        freq[a[i]].push_back(i);
    }

    vector<int> b(n, 0);
    int cnt = 1;

    for (int i = 1; i <= n; i++) {
        int s = (int)freq[i].size();
        if (s % i != 0) {
            cout << -1 << "\n";
            return;
        } else {
            int c = 0;
            while (c < s) {
                for (int v = 0; v < i; v++) {
                    b[freq[i][c]] = cnt;
                    c++;
                }
                cnt++;
            }
        }
    }
    for (int x : b) cout << x << " ";
    cout << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; 
    cin >> t;
    while (t--) {
        solve();
    }
}
