#include <bits/stdc++.h>

using namespace std;

void solve()
{
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];
    if (n == 2)
    {
        if (abs(a[0] - a[1]) >= 1)
        {
            cout << "NO" << "\n";
            return;
        }
        else
        {
            cout << "YES" << "\n";
        }
    }
    else
    {
        for (int i = 0; i < n; i += 2)
        {
            int adj = a[i];
            int curr = 0;
            if (i + 1 < n)
                curr = a[i + 1];
            if (abs(adj - curr) > 1)
            {
                cout << "NO \n";
                return;
            }
        }
        cout << "YES" << "\n";
        return;
    }
}

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }
}