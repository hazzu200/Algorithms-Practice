#include <iostream>
#include <map>
#include <set>
#include <vector>

using namespace std;

int main() {
  cin.tie(0);

  int n, k;
  cin >> n >> k;

  vector<int> a(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  map<int, int> freq;
  set<pair<int, int>> st;

  auto add = [&](int val) {
    if (freq[val] > 0) {
      st.erase({freq[val], -val});
    }
    freq[val]++;
    st.insert({freq[val], -val});
  };

  auto rem = [&](int val) {
    st.erase({freq[val], -val});
    freq[val]--;
    if (freq[val] > 0) {
      st.insert({freq[val], -val});
    } else {
      freq.erase(val);
    }
  };

  for (int i = 0; i < k; i++) {
    add(a[i]);
  }

  cout << -st.rbegin()->second;

  for (int i = k; i < n; i++) {
    add(a[i]);
    rem(a[i - k]);
    cout << " " << -st.rbegin()->second;
  }

  cout << "\n";

  return 0;
}
