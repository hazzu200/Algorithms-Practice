#include <bits/stdc++.h>

using namespace std;

int main() {
  int n;
  cin >> n;

  vector<long long> a(n * 2);
  for (int i = 0; i < n; i++) {
    cin >> a[i];

    a[i + n] = a[i];
  }

  int k = (n + 1) / 2;

  vector<long long> pref(n * 2 + 1, 0);
  for (int i = 0; i < n * 2; i++) {
    pref[i + 1] = pref[i] + a[i];
  }
  vector<long long> s;
  for (int i = 0; i <= n + k - 2; i++) {
    s.push_back(pref[i + k] - pref[i]);
  }

  deque<int> dq;

  long long maxMin = 0;

  for (int i = 0; i < n; i++) {
    if (!dq.empty() && dq.front() <= i - k) {
      dq.pop_front();
    }
    while (!dq.empty() && s[dq.back() >= s[i]]) {
      dq.pop_back();
    }

    dq.push_back(i);

    if (i >= k - 1) {
      maxMin = max(maxMin, s[dq.front()]);
    }
  }
}
