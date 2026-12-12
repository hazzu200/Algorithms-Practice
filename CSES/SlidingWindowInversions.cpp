#include <bits/stdc++.h>

using namespace std;

struct Fenwick {
  int n;
  vector<int> bit;

  Fenwick(int sz) {
    n = sz;
    bit.assign(n + 1, 0);
  }

  void add(int idx, int val) {
    for (; idx <= n; idx += idx & -idx) {
      bit[idx] += val;
    }
  }
  int query(int idx) {
    int res = 0;
    for (; idx > 0; idx -= idx & -idx) {
      res += bit[idx];
    }

    return res;
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int k, n;
  cin >> n >> k;

  vector<int> a(n);
  for (int i = 0; i < n; i++)
    cin >> a[i];
  vector<int> raw = a;
  sort(raw.begin(), raw.end());
  raw.erase(unique(raw.begin(), raw.end()), raw.end());

  for (int i = 0; i < n; i++) {
    a[i] = lower_bound(raw.begin(), raw.end(), a[i]) - raw.begin() + 1;
  }

  int m = raw.size();
  Fenwick fw(m);
  long long inv = 0;
  for (int i = 0; i < k; i++) {
    inv += i - fw.query(a[i]);
    fw.add(a[i], 1);
  }

  cout << inv;

  for (int i = k; i < n; i++) {
    int out = a[i - k];
    int in = a[i];
    fw.add(out, -1);
    inv -= fw.query(out - 1);
    inv += k - 1 - fw.query(in);
    fw.add(in, 1);
    cout << " " << inv;
  }

  cout << "\n";
}
