#include <algorithm>
#include <iostream>
#include <stack>
#include <vector>

using namespace std;

const int logN = 20;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n, q;
  if (!(cin >> n >> q))
    return 0;

  vector<long long> a(n + 2);
  vector<long long> pSum(n + 2, 0);

  for (int i = 1; i <= n; i++) {
    cin >> a[i];
    pSum[i] = pSum[i - 1] + a[i];
  }

  a[n + 1] = 2e18;

  vector<int> nge(n + 2);
  stack<int> st;
  st.push(n + 1);

  for (int i = n; i >= 1; i--) {
    while (!st.empty() && a[st.top()] <= a[i]) {
      st.pop();
    }
    nge[i] = st.top();
    st.push(i);
  }
  nge[n + 1] = n + 1;

  vector<vector<int>> up(n + 2, vector<int>(logN));
  vector<vector<long long>> sumUp(n + 2, vector<long long>(logN));

  for (int i = 1; i <= n + 1; i++) {
    up[i][0] = nge[i];
    if (i <= n) {
      sumUp[i][0] = a[i] * (nge[i] - i);
    } else {
      sumUp[i][0] = 0;
    }
  }

  for (int k = 1; k < logN; k++) {
    for (int i = 1; i <= n + 1; i++) {
      up[i][k] = up[up[i][k - 1]][k - 1];
      sumUp[i][k] = sumUp[i][k - 1] + sumUp[up[i][k - 1]][k - 1];
    }
  }

  while (q--) {
    int l, r;
    cin >> l >> r;

    int curr = l;
    long long totalMaxSum = 0;

    for (int k = logN - 1; k >= 0; k--) {
      if (up[curr][k] <= r) {
        totalMaxSum += sumUp[curr][k];
        curr = up[curr][k];
      }
    }

    totalMaxSum += a[curr] * (r - curr + 1);

    long long actualSum = pSum[r] - pSum[l - 1];
    cout << totalMaxSum - actualSum << "\n";
  }

  return 0;
}
