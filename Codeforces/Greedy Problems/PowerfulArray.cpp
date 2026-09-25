#include <bits/stdc++.h>

using namespace std;

const int MAXN = 1000005;
long long freq[MAXN];
long long currentPow = 0;

int BLOCKSIZE;

struct Query {
  int l, r, id;
};

bool cmp(Query a, Query b) {
  int cageA = a.l / BLOCKSIZE;
  int cageB = b.l / BLOCKSIZE;

  if (cageA != cageB) {
    return cageA < cageB;
  }

  if (cageA % 2 == 1) {
    return a.r > b.r;
  }

  return a.r < b.r;
}

void add(long long x) {
  currentPow -= (freq[x] * freq[x] * x);
  freq[x]++;
  currentPow += (freq[x] * freq[x] * x);
}

void remove(long long x) {
  currentPow -= (freq[x] * freq[x] * x);
  freq[x]--;
  currentPow += (freq[x] * freq[x] * x);
}

int main() {
  int n, t;
  cin >> n >> t;

  vector<long long> a(n + 1);

  for (int i = 1; i <= n; i++) {
    cin >> a[i];
  }

  BLOCKSIZE = max(1, (int)sqrt(n));
  vector<Query> queries(t);

  for (int i = 0; i < t; i++) {
    cin >> queries[i].l >> queries[i].r;
    queries[i].id = i;
  }

  sort(queries.begin(), queries.end(), cmp);

  int currL = 1;
  int currR = 0;
  vector<long long> ans(t);
  for (int i = 0; i < t; i++) {
    int l = queries[i].l;
    int r = queries[i].r;

    while (currL > l) {
      currL--;
      add(a[currL]);
    }
    while (currR < r) {
      currR++;
      add(a[currR]);
    }
    while (currL < l) {
      remove(a[currL]);
      currL++;
    }
    while (currR > r) {
      remove(a[currR]);
      currR--;
    }

    ans[queries[i].id] = currentPow;
  }
  for (int i = 0; i < t; i++) {
    cout << ans[i] << "\n";
  }
}
