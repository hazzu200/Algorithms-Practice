#include <iostream>
#include <vector>

using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t;
  cin >> t;
  while (t--) {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> a(n, vector<int>(m));
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < m; ++j) {
        cin >> a[i][j];
      }
    }

    vector<int> rowB(n * m + 1), colB(n * m + 1);
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < m; ++j) {
        int val;
        cin >> val;
        rowB[val] = i;
        colB[val] = j;
      }
    }

    bool possible = true;

    for (int i = 0; i < n; ++i) {
      int target_row = rowB[a[i][0]];
      for (int j = 1; j < m; ++j) {
        if (rowB[a[i][j]] != target_row) {
          possible = false;
          break;
        }
      }
      if (!possible)
        break;
    }

    if (possible) {
      for (int j = 0; j < m; ++j) {
        int target_col = colB[a[0][j]];
        for (int i = 1; i < n; ++i) {
          if (colB[a[i][j]] != target_col) {
            possible = false;
            break;
          }
        }
        if (!possible)
          break;
      }
    }

    if (possible) {
      cout << "YES\n";
    } else {
      cout << "NO\n";
    }
  }

  return 0;
}
