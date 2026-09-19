#include <iostream>
#include <vector>

using namespace std;

const int B = 300;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int n, m, q;
  if (!(cin >> n >> m >> q))
    return 0;

  vector<long long> a(n + 1);
  for (int i = 1; i <= n; i++) {
    cin >> a[i];
  }

  vector<vector<int>> S(m + 1);
  vector<long long> sumVal(m + 1, 0);
  vector<int> heavyIdx(m + 1, -1);
  vector<int> heavySets;

  for (int k = 1; k <= m; k++) {
    int sz;
    cin >> sz;
    S[k].resize(sz);
    for (int i = 0; i < sz; i++) {
      cin >> S[k][i];
      sumVal[k] += a[S[k][i]];
    }

    if (sz > B) {
      heavyIdx[k] = heavySets.size();
      heavySets.push_back(k);
    }
  }

  int H = heavySets.size();

  vector<vector<int>> overlap(m + 1, vector<int>(H, 0));
  vector<bool> inHeavy(n + 1, false);

  for (int h = 0; h < H; h++) {
    int heavyID = heavySets[h];
    for (int idx : S[heavyID]) {
      inHeavy[idx] = true;
    }
    for (int k = 1; k <= m; k++) {
      int cnt = 0;
      for (int idx : S[k]) {
        if (inHeavy[idx])
          cnt++;
      }
      overlap[k][h] = cnt;
    }
    for (int idx : S[heavyID]) {
      inHeavy[idx] = false;
    }
  }

  vector<long long> lazy(H, 0);

  while (q--) {
    char type;
    cin >> type;

    if (type == '+') {
      int k;
      long long x;
      cin >> k >> x;

      if (heavyIdx[k] == -1) {
        for (int idx : S[k]) {
          a[idx] += x;
        }
        for (int h = 0; h < H; h++) {
          sumVal[heavySets[h]] += x * overlap[k][h];
        }
      } else {
        lazy[heavyIdx[k]] += x;
      }
    } else if (type == '?') {
      int k;
      cin >> k;
      long long res = 0;

      if (heavyIdx[k] == -1) {
        for (int idx : S[k]) {
          res += a[idx];
        }
        for (int h = 0; h < H; h++) {
          res += lazy[h] * overlap[k][h];
        }
      } else {
        res = sumVal[k];
        for (int h = 0; h < H; h++) {
          res += lazy[h] * overlap[k][h];
        }
      }
      cout << res << "\n";
    }
  }

  return 0;
}
