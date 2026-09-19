#include <bits/stdc++.h>

using namespace std;

struct Day {
  int id;
  int k;
  vector<int> f;
};
int main() {
  int t;
  cin >> t;
  while (t--) {
    int n, m;
    cin >> n >> m;

    vector<Day> d(m);
    for (int i = 0; i < m; i++) {
      d[i].id = i;
      cin >> d[i].k;
      d[i].f.resize(d[i].k);
      for (int j = 0; j < d[i].k; j++) {
        cin >> d[i].f[j];
      }
    }

    sort(d.begin(), d.end(),
         [](const Day &a, const Day &b) { return a.k < b.k; });
    vector<int> ans(m);

    vector<int> freq(n + 1, 0);
    for (int i = 0; i < m; i++) {
      int bf = -1;
      int minF = 1e9;

      for (int f : d[i].f) {
        if (freq[f] < minF) {
          minF = freq[f];
          bf = f;
        }
      }

      freq[bf]++;
      ans[d[i].id] = bf;
    }

    bool p = true;

    for (int i = 1; i <= n; i++) {
      if (freq[i] > ((m + 1) / 2)) {
        p = !p;
        break;
      }
    }
    if (p) {
      cout << "YES" << "\n";
      for (int &x : ans) {
        cout << x << " ";
      }
      cout << "\n";

    } else {
      cout << "NO" << "\n";
      continue;
    }
  }
}
