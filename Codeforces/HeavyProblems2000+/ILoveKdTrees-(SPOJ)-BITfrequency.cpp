#include <bits/stdc++.h>

using namespace std;

#define ll long long

const int MAXN = 200005;

int a[MAXN];
vector<ll> uniqueVal;
int bitTree[MAXN];
vector<int> pos[MAXN];
int maxRank;
int n;

struct Query {
  int id;
  int k, i, l;

  bool operator<(const Query &other) const { return i < other.i; }
};

void update(int rank) {
  for (; rank <= maxRank; rank += rank & -rank) {
    bitTree[rank] += 1;
  }
}

int getSum(int rank) {
  int totalSum = 0;
  for (; rank > 0; rank -= rank & -rank) {
    totalSum += bitTree[rank];
  }
  return totalSum;
}

int getD(int k) {
  int low = 1, high = maxRank;
  int ans = -1;
  while (low <= high) {
    int mid = low + (high - low) / 2;

    if (getSum(mid) >= k) {
      ans = mid;
      high = mid - 1;
    } else {
      low = mid + 1;
    }
  }
  return ans;
}

void solve() {
  cin >> n;

  int q;
  cin >> q;

  vector<ll> rawArray(n);
  for (int j = 0; j < n; j++) {
    cin >> rawArray[j];
  }

  uniqueVal = rawArray;
  sort(uniqueVal.begin(), uniqueVal.end());
  uniqueVal.erase(unique(uniqueVal.begin(), uniqueVal.end()), uniqueVal.end());
  maxRank = uniqueVal.size();

  for (int j = 1; j <= maxRank; j++) {
    pos[j].clear();
    bitTree[j] = 0;
  }

  for (int j = 0; j < n; j++) {
    int rank = lower_bound(uniqueVal.begin(), uniqueVal.end(), rawArray[j]) -
               uniqueVal.begin() + 1;

    a[j] = rank;
    pos[rank].push_back(j);
  }

  vector<Query> queries(q);
  for (int idx = 0; idx < q; idx++) {
    queries[idx].id = idx;
    // Swapped the input order here to match k i l
    cin >> queries[idx].k >> queries[idx].i >> queries[idx].l;

    // If the problem gives 'i' as a 1-based index, uncomment the next line:
    // queries[idx].i--;
  }
  sort(queries.begin(), queries.end());

  vector<int> ans(q);
  int currIdx = 0;

  for (const auto &query : queries) {
    while (currIdx <= query.i) {
      update(a[currIdx]);
      currIdx++;
    }

    int targetRank = getD(query.k);

    if (pos[targetRank].size() < query.l) {
      ans[query.id] = -1;
    } else {
      ans[query.id] = pos[targetRank][query.l - 1];
    }
  }

  for (int idx = 0; idx < q; idx++) {
    cout << ans[idx] << "\n";
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}
