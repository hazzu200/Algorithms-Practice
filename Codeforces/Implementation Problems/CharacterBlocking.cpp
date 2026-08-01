#include <bits/stdc++.h>
using namespace std;

void solve() {
  string s1, s2;
  cin >> s1 >> s2;

  int t, q;
  cin >> t >> q;
  int n = s1.length();
  int mis = 0;

  for (int i = 0; i < n; i++) {
    if (s1[i] != s2[i]) {
      mis++;
    }
  }

  vector<int> unT(n, 0);
  queue<pair<int, int>> ql;

  auto getChar = [&](int id, int pos) -> char & {
    if (id == 1)
      return s1[pos];
    else
      return s2[pos];
  };

  for (int i = 1; i <= q; i++) {
    while (!ql.empty() && ql.front().first <= i) {
      auto [exp, p] = ql.front();
      ql.pop();

      if (unT[p] == exp) {
        if (s1[p] != s2[p]) {
          mis++;
        }
      }
    }
    int type;
    cin >> type;
    if (type == 1) {
      int pos;
      cin >> pos;
      pos--;
      if (unT[pos] <= i) {
        if (s1[pos] != s2[pos]) {
          mis--;
        }
      }

      unT[pos] = i + t;
      ql.push({i + t, pos});
    } else if (type == 2) {
      int id1, pos1, id2, pos2;
      cin >> id1 >> pos1 >> id2 >> pos2;
      pos1--;
      pos2--;

      if (unT[pos1] <= i) {
        if (s1[pos1] != s2[pos1])
          mis--;
      }
      if (pos1 != pos2 && unT[pos2] <= i) {
        if (s1[pos2] != s2[pos2])
          mis--;
      }
      swap(getChar(id1, pos1), getChar(id2, pos2));

      if (unT[pos1] <= i) {
        if (s1[pos1] != s2[pos1])
          mis++;
      }
      if (pos1 != pos2 && unT[pos2] <= i) {
        if (s1[pos2] != s2[pos2])
          mis++;
      }
    } else if (type == 3) {
      if (mis == 0) {
        cout << "YES\n";
      } else {
        cout << "NO\n";
      }
    }
  }
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
