#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

struct Fenwick {
  vector<long long> tree;
  int sz;

  Fenwick(int n) {
    sz = n;
    tree.assign(n + 1, 0);
  }

  void add(int idx, int delta) {
    for (; idx <= sz; idx += idx & -idx) {
      tree[idx] += delta;
    }
  }
  long long query(int idx) {
    long long running = 0;
    for (; idx > 0; idx -= idx & -idx) {
      running += tree[idx];
    }

    return running;
  }
};

int main() {
  int n;
  cin >> n;

  vector<long long> h(n);

  vector<long long> vals(n);

  for (int i = 0; i < n; i++) {
    cin >> h[i];
    vals[i] = h[i];
  }

  sort(vals.begin(), vals.end());
  vals.erase(unique(vals.begin(), vals.end()), vals.end());

  auto getRank = [&](long long val) {
    return lower_bound(vals.begin(), vals.end(), val) - vals.begin() + 1;
  };

  int k = vals.size();
  Fenwick leftBit(k);
  Fenwick rightBit(k);

  for (int i = 0; i < n; i++) {
    rightBit.add(getRank(h[i]), 1);
  }

  long long total = 0;

  for (int y = 0; y < n; y++) {
    int rk = getRank(h[y]);

    rightBit.add(rk, -1);

    long long leftCnt = leftBit.query(rk - 1);
    long long rightCnt = rightBit.query(rk - 1);

    leftBit.add(rk, 1);
    total += leftCnt * rightCnt;
  }
  cout << total << "\n";
}
