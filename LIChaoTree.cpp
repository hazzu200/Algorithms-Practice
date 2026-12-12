#include <bits/stdc++.h>
using namespace std;

const long long INF = 4e18;
const int MAX_X = 1000000;

struct Line {
  long long m, c;
  long long eval(long long x) const { return m * x + c; }
};

struct LiChaoTree {
  vector<Line> tree;

  LiChaoTree() { tree.assign(4 * MAX_X + 5, {0, INF}); }

  void insert(int node, int L, int R, Line newLine) {
    int mid = (L + R) / 2;
    if (newLine.eval(mid) < tree[node].eval(mid)) {
      swap(newLine, tree[node]);
    }
    if (L == R)
      return;

    if (newLine.eval(L) < tree[node].eval(L)) {
      insert(2 * node, L, mid, newLine);
    } else {
      insert(2 * node + 1, mid + 1, R, newLine);
    }
  }

  long long query(int node, int L, int R, long long x) {
    long long res = tree[node].eval(x);
    if (L == R)
      return res;

    int mid = (L + R) / 2;
    if (x <= mid) {
      return min(res, query(2 * node, L, mid, x));
    } else {
      return min(res, query(2 * node + 1, mid + 1, R, x));
    }
  }

  void add_line(long long m, long long c) { insert(1, 0, MAX_X, {m, c}); }

  long long get_min(long long x) { return query(1, 0, MAX_X, x); }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  if (!(cin >> n))
    return 0;

  vector<long long> h(n + 1), w(n + 1), prefW(n + 1, 0);
  for (int i = 1; i <= n; ++i)
    cin >> h[i];
  for (int i = 1; i <= n; ++i) {
    cin >> w[i];
    prefW[i] = prefW[i - 1] + w[i];
  }

  vector<long long> dp(n + 1, 0);
  LiChaoTree lct;

  dp[n] = 0;
  lct.add_line(-2 * h[n], h[n] * h[n] + prefW[n - 1] + dp[n]);

  for (int i = n - 1; i >= 1; --i) {
    long long best_j = lct.get_min(h[i]);
    dp[i] = h[i] * h[i] - prefW[i] + best_j;

    lct.add_line(-2 * h[i], h[i] * h[i] + prefW[i - 1] + dp[i]);
  }

  cout << dp[1] << "\n";
  return 0;
}
