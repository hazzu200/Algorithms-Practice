#include <bits/stdc++.h>

using namespace std;

int main() {
  int n;
  cin >> n;
  vector<int> x(n + 1, 0);
  map<int, set<int>> pos;

  for (int i = 1; i <= n; i++) {
    cin >> x[i];

    pos[x[i]].insert(i);
  }

  long long ans = 0;
  for (int i = 1; i <= n; i++) {
    const auto &s = pos[x[i]];
    auto it = s.lower_bound(i);
    int prevIdx = (it == s.begin()) ? 0 : *prev(it);

    long long leftChoices = i - prevIdx;
    long long rightchoices = n - i + 1;

    ans += leftChoices * rightchoices;
  }

  cout << ans << "\n";
}
