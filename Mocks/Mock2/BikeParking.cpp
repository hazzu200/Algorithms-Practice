#include <bits/stdc++.h>
using namespace std;

int main() {
  int n;
  cin >> n;

  vector<long long> x(n), y(n);

  for (int i = 0; i < n; i++)
    cin >> x[i];
  for (int i = 0; i < n; i++)
    cin >> y[i];
  long long upvotes = 0, downvotes = 0;
  vector<int> available;

  for (int i = 0; i < n; i++) {
    if (i > 0 && x[i - 1] > 0) {
      available.push_back(i - 1);
    }

    while (y[i] > 0 && !available.empty()) {
      int t = available.back();

      long long take = min(x[t], y[i]);
      y[i] -= take;
      x[t] -= take;
      upvotes += take;
      if (x[t] == 0)
        available.pop_back();
    }
  }

  for (int i = 0; i < n; i++) {
    long long take = min(x[i], y[i]);
    x[i] -= take;
    y[i] -= take;
  }

  for (int i = 0; i < n; i++) {
    downvotes += y[i];
  }

  long long ans = upvotes - downvotes;

  cout << ans << "\n";
}
