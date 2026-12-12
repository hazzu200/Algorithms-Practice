#include <bits/stdc++.h>

using namespace std;

int main() {
  int n;
  cin >> n;
  vector<string> s(n), t(n);
  if (n % 2 != 0) {
    cout << -1 << "\n";
    return 0;
  }
  unordered_map<string, int> id;

  for (int i = 0; i < n; i++) {
    cin >> s[i] >> t[i];

    id[s[i]] = i;
  }

  vector<int> inDegree(n, 0), love(n);

  for (int i = 0; i < n; i++) {
    love[i] = id[t[i]];
    inDegree[love[i]]++;
  }

  vector<int> taken(n, false);

  for (int i = 0; i < n; i++) {
    if (!taken[i]) {
      int j = love[i];
      if (j != i && love[j] == i) {
        taken[i] = true;
        taken[j] = true;
      }
    }
  }
  queue<int> q;
  for (int i = 0; i < n; i++)
    if (inDegree[i] == 0)
      q.push(i);
  int cost = 0;
  int hellaLonely = 0;
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    if (taken[u])
      continue;
    int v = love[u];
    if (!taken[v]) {
      cost++;
      taken[v] = true;
      taken[u] = true;
      inDegree[love[v]]--;
      if (inDegree[love[v]] == 0)
        q.push(love[v]);
    } else {
      taken[u] = true;
      hellaLonely++;
    }
  }

  for (int i = 0; i < n; i++) {
    if (!taken[i]) {
      int curr = i;
      int len = 0;
      while (!taken[curr]) {
        len++;
        taken[curr] = true;
        curr = love[curr];
      }
      cost += len / 2;
      if (len % 2 != 0)
        hellaLonely++;
    }
  }

  cout << cost + hellaLonely << "\n";
}
