#include <bits/stdc++.h>

using namespace std;

int main()
{

    int t;
    cin >> t;
    while (t--)
    {

        int n, m;
        cin >> n >> m;
        bool u = false;
        if (m == 1)
        {
            int x;
            cin >> x;
            cout << n - x + 1 << "\n";
            u  = true;
        }
        if (!u)
        {
            vector<int> a(m);
            for (int i = 0; i < m; i++)
            {
                cin >> a[i];
            }
            bool ascending = true;
            for (int i = 0; i < m-1; i++)
            {
                if (a[i] >= a[i + 1])
                {
                    cout << 1 << "\n";
                    ascending = false;
                    break;
                }
            }
            if (ascending)
            {
                int maxNumber = *max_element(a.begin(), a.end());
                cout << n - maxNumber + 1 << "\n";
            }
        }
    }

    return 0;
}