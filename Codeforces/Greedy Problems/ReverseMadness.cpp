#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n, k;
  cin >> n >> k;
  string s;
  cin >> s;

  vector<int> l(k), r(k);
  for (int i = 0; i < k; i++) {
    cin >> l[i];
    l[i]--;
  }
  for (int i = 0; i < k; i++) {
    cin >> r[i];
    r[i]--;
  }
  int q;
  cin >> q;
  vector<int> diff(n + 1, 0);
  while (q--) {
    int x;
    cin >> x;

    x--;

    int idx = lower_bound(r.begin(), r.end(), x) - r.begin();

    int L = l[idx];
    int R = r[idx];

    int a = min(x, L + R - x);
    diff[a]++;
  }

  for (int idx = 0; idx < k; idx++) {
    int L = l[idx];
    int R = r[idx];
    int running = 0;
    for (int i = L; i <= L + (R - L) / 2; i++) {
      running += diff[i];
      if (running % 2 != 0) {
        swap(s[i], s[L + R - i]);
      }
    }
  }

  cout << s << "\n";
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
