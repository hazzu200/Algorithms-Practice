// its a cses problem 
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n, x;
    cin >> n >> x;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    // map: sum -> list of pairs (indices)
    map<ll, vector<pair<int, int>>> sumPairs;

    // Generate all pairs
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            sumPairs[a[i] + a[j]].push_back({i, j});
        }
    }

    // Try to find two sums that add up to x
    for (auto &[sum1, vec1] : sumPairs) {
        ll sum2 = x - sum1;
        if (sumPairs.find(sum2) != sumPairs.end()) {
            auto &vec2 = sumPairs[sum2];
            for (auto &[i1, j1] : vec1) {
                for (auto &[i2, j2] : vec2) {
                    // Make sure indices are distinct
                    if (i1 != i2 && i1 != j2 && j1 != i2 && j1 != j2) {
                        cout << i1 + 1 << " " << j1 + 1 << " " << i2 + 1 << " " << j2 + 1 << "\n";
                        return 0;
                    }
                }
            }
        }
    }

    cout << "IMPOSSIBLE\n";
    return 0;
}