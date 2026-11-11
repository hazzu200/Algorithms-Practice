#include <bits/stdc++.h>
using namespace std;

int block_size;

struct Query {
  int l, r, id;
  bool operator<(const Query &other) const {
    int b1 = l / block_size;
    int b2 = other.l / block_size;
    if (b1 != b2)
      return b1 < b2;
    return (b1 & 1) ? (r < other.r) : (r > other.r);
  }
};

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n, q;
  if (!(cin >> n >> q))
    return 0;

  vector<int> a(n + 1);
  vector<int> vals;
  vals.reserve(n);

  for (int i = 1; i <= n; i++) {
    cin >> a[i];
    vals.push_back(a[i]);
  }

  sort(vals.begin(), vals.end());
  vals.erase(unique(vals.begin(), vals.end()), vals.end());

  for (int i = 1; i <= n; i++) {
    a[i] = lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin();
  }

  block_size = max(1, static_cast<int>(n / sqrt(q)));

  vector<Query> queries(q);
  for (int i = 0; i < q; i++) {
    cin >> queries[i].l >> queries[i].r;
    queries[i].id = i;
  }

  sort(queries.begin(), queries.end());

  int distinct_count = 0;
  vector<int> freq(vals.size(), 0);

  auto add = [&](int val) {
    if (freq[val] == 0) {
      distinct_count++;
    }
    freq[val]++;
  };

  auto remove = [&](int val) {
    freq[val]--;
    if (freq[val] == 0) {
      distinct_count--;
    }
  };

  vector<int> ans(q);
  int cur_l = 1, cur_r = 0;

  for (const auto &qry : queries) {
    while (cur_l > qry.l)
      add(a[--cur_l]);
    while (cur_r < qry.r)
      add(a[++cur_r]);
    while (cur_l < qry.l)
      remove(a[cur_l++]);
    while (cur_r > qry.r)
      remove(a[cur_r--]);
    ans[qry.id] = distinct_count;
  }

  for (int i = 0; i < q; i++) {
    cout << ans[i] << "\n";
  }

  return 0;
}
