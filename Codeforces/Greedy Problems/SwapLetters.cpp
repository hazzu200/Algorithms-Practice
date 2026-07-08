
#include <bits/stdc++.h>

using namespace std;

int main() {
  int n;
  cin >> n;
  string s, t;
  cin >> s >> t;
  vector<int> ab;
  vector<int> ba;
  for (int i = 0; i < n; i++) {
    if (s[i] == 'a' && t[i] == 'b')
      ab.push_back(i + 1);
    if (s[i] == 'b' && t[i] == 'a')
      ba.push_back(i + 1);
  }

  if ((ab.size() + ba.size()) % 2 != 0) {
    cout << -1 << "\n";
    return 0;
  }
  vector<pair<int, int>> op;

  while (ab.size() >= 2) {
    int i = ab.back();
    ab.pop_back();
    int j = ab.back();
    ab.pop_back();
    op.push_back({i, j});
  }
  while (ba.size() >= 2) {
    int i = ba.back();
    ba.pop_back();
    int j = ba.back();
    ba.pop_back();
    op.push_back({i, j});
  }

  if (!ab.empty() && !ba.empty()) {
    int i = ab.back();
    int j = ba.back();
    op.push_back({i, i});
    op.push_back({i, j});
  }

  cout << op.size() << "\n";
  for (auto &x : op) {
    cout << x.first << " " << x.second << "\n";
  }
}
