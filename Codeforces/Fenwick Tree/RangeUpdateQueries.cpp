#include <bits/stdc++.h>

using namespace std;

int main() {
  int n, q;
  cin >> n >> q;

  vector<long long> tree(n + 1, 0);
  auto add = [&](int idx, int val) -> void {
    for (; idx <= n; idx += idx & -idx) {
      tree[idx] += val;
    }
  };

  auto query = [&](int idx) -> long long {
    long long sum = 0;
    for (; idx > 0; idx -= idx & -idx) {
      sum += tree[idx];
    }
    return sum;
  };

  vector<long long> a(n + 1, 0);

  for (int i = 1; i <= n; i++) {
    long long x;
    cin >> x;
    a[i] = x;
  }

  while (q--) {
    int type;
    cin >> type;

    if (type == 1) {
      int a, b;
      long long val;
      cin >> a >> b >> val;

      add(a, val);
      add(b + 1, -val);
    } else {
      int k;
      cin >> k;

      cout << a[k] + query(k) << "\n";
    }
  }
}
