#include <iostream>
#include <string>
#include <vector>

using namespace std;

void solve() {
  int n;
  cin >> n;
  string s;
  cin >> s;

  vector<int> ans(n);
  vector<int> available_zeros;
  vector<int> available_ones;
  int bucket_counter = 0;

  for (int i = 0; i < n; i++) {
    if (s[i] == '0') {
      if (available_ones.empty()) {
        bucket_counter++;
        ans[i] = bucket_counter;
        available_zeros.push_back(bucket_counter);
      } else {
        int id = available_ones.back();
        available_ones.pop_back();
        ans[i] = id;
        available_zeros.push_back(id);
      }
    } else { // s[i] == '1'
      if (available_zeros.empty()) {
        bucket_counter++;
        ans[i] = bucket_counter;
        available_ones.push_back(bucket_counter);
      } else {
        int id = available_zeros.back();
        available_zeros.pop_back();
        ans[i] = id;
        available_ones.push_back(id);
      }
    }
  }

  cout << bucket_counter << "\n";
  for (int i = 0; i < n; i++) {
    cout << ans[i] << (i == n - 1 ? "" : " ");
  }
  cout << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t;
  cin >> t;
  while (t--) {
    solve();
  }

  return 0;
}
