#include <bits/stdc++.h>
using namespace std;
void solve() {
  int n, m;
  cin >> n >> m;
  vector<long long> a(n + 1, 0);
  for (int i = 1; i <= n; i++)
    cin >> a[i];

  int ops = 0;
  long long sum = 0;
  priority_queue<long long> maxHeap;
  for (int i = m; i >= 2; i--) {
    if (a[i] > 0) {
      maxHeap.push(a[i]);
    }

    sum += a[i];
    while (sum > 0) {
      long long top = maxHeap.top();
      maxHeap.pop();
      sum -= 2 * top;
      ops++;
    }
  }

  sum = 0;
  priority_queue<long long, vector<long long>, greater<>> minHeap;
  for (int i = m + 1; i <= n; i++) {
    if (a[i] < 0) {
      minHeap.push(a[i]);
    }

    sum += a[i];
    while (sum < 0) {
      long long top = minHeap.top();
      minHeap.pop();
      sum -= 2 * top;
      ops++;
    }
  }
  cout << ops << "\n";
}
int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
