#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;
        vector<long long> times(2*n);
        for (int i = 0; i < 2*n; i++) cin >> times[i];

        sort(times.begin(), times.end());

        vector<long long> diffs;
        // Compute consecutive differences (intervals)
        for (int i = 1; i < 2*n; i += 2) {
            diffs.push_back(times[i] - times[i-1]);
        }

        // Compute prefix sums
        vector<long long> prefix(diffs.size() + 1, 0);
        for (int i = 0; i < diffs.size(); i++) {
            prefix[i+1] = prefix[i] + diffs[i];
        }

        // Output total stay for k = 1..n
        for (int k = 1; k <= n; k++) {
            cout << prefix[k] << " ";
        }
        cout << "\n";
    }

    return 0;
}