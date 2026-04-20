#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long x;
    cin >> n >> x;
    
    vector<pair<long long,int>> a(n); // {value, original_index}
    for (int i = 0; i < n; i++) {
        cin >> a[i].first;
        a[i].second = i + 1; // store 1-based index
    }
    
    sort(a.begin(), a.end());
    
    for (int i = 0; i < n; i++) {
        int l = i + 1;
        int r = n - 1;
        while (l < r) {
            long long sum = a[i].first + a[l].first + a[r].first;
            if (sum == x) {
                cout << a[i].second << " " << a[l].second << " " << a[r].second << "\n";
                return 0;
            } else if (sum < x) {
                l++;
            } else {
                r--;
            }
        }
    }
    
    cout << "IMPOSSIBLE\n";
    return 0;
}