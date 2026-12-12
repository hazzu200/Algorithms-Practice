#include <bits/stdc++.h>
using namespace std;

struct Station {
  long long R, K;
};

struct Passenger {
  long long D, C;
};

long long X, W, T;
int N, M;
vector<Passenger> P;
vector<Station> stations;
vector<long long> need, min_k;
vector<__int128> prefC, memo;
vector<bool> vis;

__int128 solve(int idx) {
  if (idx == M + 1)
    return 0;
  if (vis[idx])
    return memo[idx];

  __int128 best = (__int128)need[idx] * W + solve(idx + 1);

  for (int end = idx; end <= M; end++) {
    if (min_k[end] == -1)
      continue;
    __int128 count = end - idx + 1;
    __int128 water = count * min_k[end] * W;
    __int128 refunds = prefC[end] - prefC[idx - 1];
    __int128 total = water + refunds + solve(end + 1);
    if (total < best)
      best = total;
  }

  vis[idx] = true;
  return memo[idx] = best;
}

void print128(__int128 x) {
  if (x == 0) {
    cout << 0 << '\n';
    return;
  }
  string s;
  while (x > 0) {
    s.push_back(char('0' + (x % 10)));
    x /= 10;
  }
  reverse(s.begin(), s.end());
  cout << s << '\n';
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> X >> N >> W >> M >> T;

  stations.resize(N);
  for (int i = 0; i < N; i++) {
    long long S;
    cin >> S;
    stations[i] = {S % T, S / T};
  }

  P.resize(M + 1);
  for (int j = 1; j <= M; j++) {
    cin >> P[j].D >> P[j].C;
  }

  sort(P.begin() + 1, P.end(),
       [](const Passenger &a, const Passenger &b) { return a.D < b.D; });

  need.resize(M + 1);
  prefC.assign(M + 1, 0);
  for (int j = 1; j <= M; j++) {
    if (X <= P[j].D)
      need[j] = 0;
    else
      need[j] = (X - 1 - P[j].D) / T + 1;
    prefC[j] = prefC[j - 1] + P[j].C;
  }

  min_k.resize(M + 1);
  for (int end = 1; end <= M; end++) {
    long long best_k = -1;
    for (int i = 0; i < N; i++) {
      if (stations[i].R > P[end].D) {
        if (best_k == -1 || stations[i].K < best_k) {
          best_k = stations[i].K;
        }
      }
    }
    min_k[end] = best_k;
  }

  memo.assign(M + 1, 0);
  vis.assign(M + 1, false);

  __int128 driver_cost = (__int128)((X - 1) / T + 1) * W;
  __int128 ans = driver_cost + solve(1);
  print128(ans);

  return 0;
}
