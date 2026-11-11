#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n;
  long long d;
  if (!(cin >> n >> d))
    return 0;

  vector<long long> a(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  vector<int> suff(n);
  vector<long long> tailsSuff;

  for (int i = n - 1; i >= 0; i--) {
    auto it = lower_bound(tailsSuff.begin(), tailsSuff.end(), a[i],
                          greater<long long>());
    int idx = distance(tailsSuff.begin(), it);
    suff[i] = idx + 1;
    if (it == tailsSuff.end()) {
      tailsSuff.push_back(a[i]);
    } else {
      *it = a[i];
    }
  }

  int maxLis = 0;
  vector<long long> tailsPref;

  for (int k = 0; k < n; k++) {
    auto itQuery = lower_bound(tailsPref.begin(), tailsPref.end(), a[k] + d);
    int prefLen = distance(tailsPref.begin(), itQuery);

    maxLis = max(maxLis, prefLen + suff[k]);

    auto itInsert = lower_bound(tailsPref.begin(), tailsPref.end(), a[k]);
    if (itInsert == tailsPref.end()) {
      tailsPref.push_back(a[k]);
    } else {
      *itInsert = a[k];
    }
  }

  cout << maxLis << "\n";

  return 0;
}
