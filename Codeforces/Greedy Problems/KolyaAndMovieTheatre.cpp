#include <bits/stdc++.h>
#include <queue>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n, m;
    cin >> n >> m;
    long long d;
    cin >> d;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++)
      cin >> a[i];
    priority_queue<long long, vector<long long>, greater<>> minHeap;

    long long heapSum = 0;
    long long maxScore = 0;

    for (int i = 1; i <= n; i++) {
      long long current = a[i] + heapSum - (i * d);

      maxScore = max(current, maxScore);

      if (a[i] > 0) {
        minHeap.push(a[i]);
        heapSum += a[i];
      }
      if (minHeap.size() > m - 1) {
        heapSum -= minHeap.top();

        minHeap.pop();
      }
    }

    cout << maxScore << "\n";
  }
}
