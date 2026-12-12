#include <algorithm>
#include <iostream>
#include <map>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;
int n;
vector<int> x, R;
vector<long long> memo, sufMemo;

long long suf(int i);

long long solve(int i) {
  if (i == n + 1)
    return 1;
  if (memo[i] != -1)
    return memo[i];

  long long ways = (suf(i + 1) - suf(R[i] + 2) + MOD) % MOD;
  return memo[i] = ways;
}

long long suf(int i) {
  if (i > n + 1)
    return 0;
  if (sufMemo[i] != -1)
    return sufMemo[i];

  return sufMemo[i] = (solve(i) + suf(i + 1)) % MOD;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> n;
  x.resize(n + 1);
  for (int i = 1; i <= n; i++)
    cin >> x[i];

  R.assign(n + 2, n);
  map<int, int> nextPos;
  for (int i = n; i >= 1; i--) {
    int dup = nextPos.count(x[i]) ? nextPos[x[i]] : (n + 1);
    R[i] = min(R[i + 1], dup - 1);
    nextPos[x[i]] = i;
  }

  memo.assign(n + 2, -1);
  sufMemo.assign(n + 3, -1);

  cout << solve(1) << "\n";
  return 0;
}
