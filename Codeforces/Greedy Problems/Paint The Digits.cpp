#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

void solve() {
  int n;
  cin >> n;
  string s;
  cin >> s;

  for (int x = 0; x <= 9; ++x) {
    string result(n, '0');
    string s1 = "";
    string s2 = "";
    int last_less = -1;

    for (int i = 0; i < n; ++i) {
      if (s[i] - '0' < x) {
        last_less = i;
      }
    }

    for (int i = 0; i < n; ++i) {
      int val = s[i] - '0';

      if (val < x) {
        result[i] = '1';
        s1 += s[i];
      } else if (val > x) {
        result[i] = '2';
        s2 += s[i];
      } else {
        if (i > last_less) {
          result[i] = '1';
          s1 += s[i];
        } else {
          result[i] = '2';
          s2 += s[i];
        }
      }
    }

    string combined = s1 + s2;
    bool is_sorted = true;
    for (int i = 0; i < n - 1; ++i) {
      if (combined[i] > combined[i + 1]) {
        is_sorted = false;
        break;
      }
    }

    if (is_sorted) {
      cout << result << "\n";
      return;
    }
  }

  cout << "-\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t;
  if (cin >> t) {
    while (t--) {
      solve();
    }
  }
  return 0;
}
