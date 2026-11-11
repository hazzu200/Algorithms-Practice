#include <iostream>
#include <map>
#include <vector>

using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int n, k;
  cin >> n >> k;

  vector<int> a(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  map<int, int> mp;
  int current = 0;

  for (int i = 0; i < k; i++) {
    if (++mp[a[i]] == 1) {
      current++;
    }
  }

  cout << current;

  for (int i = k; i < n; i++) {
    if (++mp[a[i]] == 1) {
      current++;
    }
    if (--mp[a[i - k]] == 0) {
      current--;
      mp.erase(a[i - k]);
    }
    cout << " " << current;
  }

  cout << "\n";

  return 0;
}
