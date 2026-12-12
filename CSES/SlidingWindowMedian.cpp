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
  int target = (k + 1) / 2;

  auto balance = [&]() {
    while ((int)low.size() > target) {
      high.insert(*low.rbegin());
      low.erase(prev(low.end()));
    }
    while ((int)low.size() < target) {
      low.insert(*high.begin());
      high.erase(high.begin());
    }
  };

  auto add = [&](long long val) {
    if (low.empty() || val <= *low.rbegin()) {
      low.insert(val);
    } else {
      high.insert(val);
    }
  };

  auto remove = [&](long long val) {
    if (val <= *low.rbegin()) {
      low.erase(low.find(val));
    } else {
      high.erase(high.find(val));
    }
  };

  for (int i = 0; i < k; i++) {
    add(a[i]);
  }
  balance();
  cout << *low.rbegin();

  for (int i = k; i < n; i++) {
    add(a[i]);
    remove(a[i - k]);
    balance();
    cout << " " << *low.rbegin();
  }
  cout << "\n";

  return 0;
}
