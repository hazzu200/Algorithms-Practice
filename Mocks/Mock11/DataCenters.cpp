#include <bits/stdc++.h>
#include <queue>

using namespace std;

int main() {
  int n, s;
  cin >> n >> s;

  vector<long long> a(n);
  for (int i = 0; i < n; i++)
    cin >> a[i];

  vector<long long> tmp(n);

  sort(a.begin(), a.end(), greater<>());
  while (s--) {
    long long m;
    int c;
    cin >> m >> c;
    for (int i = 0; i < c; i++)
      a[i] -= m;
    merge(a.begin(), a.begin() + c, a.begin() + c, a.end(), tmp.begin(),
          greater<>());
    swap(tmp, a);
  }
  for (int i = 0; i < n; i++)
    cout << a[i] << (i + 1 == n ? "\n" : " ");
}
