#include <algorithm>
#include <iostream>
#include <stack>
#include <vector>

using namespace std;

const long long MOD = 1e9 + 7;

struct Block {
  long long h, w;
};

long long nC2(long long n) {
  long long a = n, b = n - 1;
  if (a % 2 == 0)
    a /= 2;
  else
    b /= 2;
  return ((a % MOD) * (b % MOD)) % MOD;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;

  vector<long long> h(n), w(n);
  for (int i = 0; i < n; i++)
    cin >> h[i];
  for (int i = 0; i < n; i++)
    cin >> w[i];

  h.push_back(0);
  w.push_back(0);

  stack<Block> st;
  long long ans = 0;

  for (int i = 0; i <= n; i++) {
    long long curH = h[i];
    long long curW = w[i];
    long long accW = 0;

    while (!st.empty() && st.top().h >= curH) {
      Block top = st.top();
      st.pop();

      accW += top.w;
      long long leftH = st.empty() ? 0 : st.top().h;
      long long hLow = max(leftH, curH);

      long long waysH = (nC2(top.h + 1) - nC2(hLow + 1) + MOD) % MOD;
      long long waysW = nC2(accW + 1);

      ans = (ans + waysH * waysW) % MOD;
    }

    st.push({curH, curW + accW});
  }

  cout << ans << "\n";
  return 0;
}
