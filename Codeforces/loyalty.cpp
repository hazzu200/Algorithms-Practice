#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define int long long

void Solve()
{
    ll n, x;
    cin >> n >> x;
    vector<ll> arr(n);
    for (auto& it : arr)
        cin >> it;
    sort(arr.begin(), arr.end());
    vector<ll> ans;
    ll s = 0, point = 0;
    ll smol = 0, large = n - 1;
    while (smol <= large) {
        ll nextLevelUpNeed = x - (s % x);
        if (arr[large] >= nextLevelUpNeed) {
            s += arr[large];
            ans.push_back(arr[large]);
            point += arr[large];
            large--;
        } else {
            s += arr[smol];
            ans.push_back(arr[smol]);
            smol++;
        }
    }
    cout << point << '\n';
    for (auto& it : ans)
        cout << it << ' ';
    cout << '\n';
}

int32_t main()
{
    ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    cin >> t;
    for (int i = 1; i <= t; i++) {
        Solve();
    }
    return 0;
}