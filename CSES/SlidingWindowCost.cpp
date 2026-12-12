#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, k;
  cin >> n >> k;

  vector<long long> a(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  multiset<long long> low, high;
  long long sum_low = 0, sum_high = 0;
  int target = (k + 1) / 2;

  auto balance = [&]() {
    while ((int)low.size() > target) {
      long long val = *low.rbegin();
      low.erase(prev(low.end()));
      sum_low -= val;
      high.insert(val);
      sum_high += val;
    }
    while ((int)low.size() < target && !high.empty()) {
      long long val = *high.begin();
      high.erase(high.begin());
      sum_high -= val;
      low.insert(val);
      sum_low += val;
    }
  };

  auto add = [&](long long val) {
    if (low.empty() || val <= *low.rbegin()) {
      low.insert(val);
      sum_low += val;
    } else {
      high.insert(val);
      sum_high += val;
    }
  };

  auto remove = [&](long long val) {
    if (val <= *low.rbegin()) {
      low.erase(low.find(val));
      sum_low -= val;
    } else {
      high.erase(high.find(val));
      sum_high -= val;
    }
  };

  auto cost = [&]() -> long long {
    long long m = *low.rbegin();
    return ((long long)low.size() * m - sum_low) +
           (sum_high - (long long)high.size() * m);
  };

  for (int i = 0; i < k; i++) {
    add(a[i]);
  }
  balance();

  cout << cost();

  for (int i = k; i < n; i++) {
    add(a[i]);
    remove(a[i - k]);
    balance();
    cout << " " << cost();
  }
  cout << "\n";

  return 0;
}
