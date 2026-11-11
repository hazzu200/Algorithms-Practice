#include <bits/stdc++.h>
using namespace std;
struct Job {
  int day, id;
};

int main() {
  int n, d, m;
  cin >> n >> d >> m;

  vector<Job> jobs(m);

  vector<int> cnt(n + 1, 0);

  for (int i = 0; i < m; i++) {
    cin >> jobs[i].day;

    jobs[i].id = i + 1;
    cnt[jobs[i].day]++;
  }

  auto check = [&](int k) -> bool {
    vector<int> c = cnt;

    int oldest = 1;

    for (int t = 1; t <= n; t++) {
      int cap = k;

      while (cap > 0 && oldest <= t) {
        int take = min(cap, c[oldest]);
        c[oldest] -= take;
        cap -= take;
        if (c[oldest] == 0) {
          oldest++;
        }
      }

      if (oldest <= t - d && c[oldest] > 0) {
        return false;
      }
    }

    return true;
  };

  int low = 1, high = m, ans = m;

  while (low <= high) {
    int mid = low + (high - low) / 2;

    if (check(mid)) {
      ans = mid;
      high = mid - 1;
    } else {
      low = mid + 1;
    }
  }

  cout << ans << "\n";

  sort(jobs.begin(), jobs.end(),
       [&](const Job &a, const Job &b) { return a.day < b.day; });

  int jobPtr = 0;

  for (int t = 1; t <= n; t++) {
    int cap = ans;

    while (cap > 0 && jobPtr < m && jobs[jobPtr].day <= t) {
      cout << jobs[jobPtr].id << " ";
      jobPtr++;
      cap--;
    }
    cout << 0 << "\n";
  }
}
