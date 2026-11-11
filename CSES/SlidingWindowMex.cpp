#include <bits/stdc++.h>

using namespace std;

int main() {
  int k, n;
  cin >> k >> n;

  vector<int> a(n, 0);
  for (int i = 0; i < n; i++)
    cin >> a[i];

  set<int> missing;
  for (int i = 0; i <= k; i++)
    missing.insert(i);

  vector<int> freq(n + 1, 0);
  auto add = [&](int x) {
    if (x <= k) {
      if (freq[x] == 0)
        missing.erase(x);
      freq[x]++;
    }
  };

  auto remove = [&](int x) {
    if (x <= k) {
      freq[x]--;
      if (freq[x] == 0)
        missing.insert(x);
    }
  };

  for (int i = 0; i < k; i++)
    add(a[i]);

  cout << *missing.begin();

  for (int i = k; i < n; i++) {
    add(a[i]);
    remove(a[i - k]);
    cout << " " << *missing.begin();
  }

  cout << "\n";
}
