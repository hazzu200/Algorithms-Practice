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

int n;
vector<long long> h, w, prefW, memo;
vector<bool> vis;
LiChaoTree lct;

long long solve(int i) {
  if (vis[i])
    return memo[i];
  vis[i] = true;

  if (i == n) {
    memo[n] = 0;
    lct.add_line(-2 * h[n], h[n] * h[n] + prefW[n - 1] + memo[n]);
    return memo[n];
  }

  solve(i + 1);

  long long best_j = lct.get_min(h[i]);
  memo[i] = h[i] * h[i] - prefW[i] + best_j;

  lct.add_line(-2 * h[i], h[i] * h[i] + prefW[i - 1] + memo[i]);
  return memo[i];
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  if (!(cin >> n))
    return 0;

  h.resize(n + 1);
  w.resize(n + 1);
  prefW.assign(n + 1, 0);
  memo.assign(n + 1, 0);
  vis.assign(n + 1, false);

  for (int i = 1; i <= n; ++i)
    cin >> h[i];
  for (int i = 1; i <= n; ++i) {
    cin >> w[i];
    prefW[i] = prefW[i - 1] + w[i];
  }

  cout << solve(1) << "\n";
  return 0;
}
