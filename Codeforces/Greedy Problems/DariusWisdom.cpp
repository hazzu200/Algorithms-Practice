#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

struct Element {
  int val;
  int id;
};

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t;
  if (!(cin >> t))
    return 0;

  while (t--) {
    int n;
    cin >> n;

    vector<Element> pos(n);
    vector<int> target(n);

    for (int i = 0; i < n; i++) {
      cin >> pos[i].val;
      pos[i].id = i + 1;
      target[i] = pos[i].val;
    }

    sort(target.begin(), target.end());
    vector<pair<int, int>> moves;

    bool progress = true;
    while (progress) {
      progress = false;
      for (int i = 0; i < n; i++) {
        if (pos[i].val == target[i])
          continue;

        for (int j = 0; j < n; j++) {
          if (i == j || pos[j].val == target[j])
            continue;

          if (abs(pos[i].val - pos[j].val) == 1) {
            if (pos[i].val == target[j] || pos[j].val == target[i]) {
              moves.push_back({pos[i].id, pos[j].id});
              swap(pos[i].val, pos[j].val);
              progress = true;
              break;
            }
          }
        }
        if (progress)
          break;
      }
    }

    while (true) {
      int first_two = -1;
      int first_zero = -1;
      int one_idx = -1;

      for (int i = 0; i < n; i++) {
        if (pos[i].val != target[i]) {
          if (pos[i].val == 2 && target[i] == 0 && first_two == -1) {
            first_two = i;
          }
          if (pos[i].val == 0 && target[i] == 2 && first_zero == -1) {
            first_zero = i;
          }
        }
        if (pos[i].val == 1 && target[i] == 1) {
          one_idx = i;
        }
      }

      if (first_two == -1 || first_zero == -1 || one_idx == -1) {
        break;
      }

      moves.push_back({pos[one_idx].id, pos[first_two].id});
      swap(pos[one_idx].val, pos[first_two].val);

      moves.push_back({pos[first_two].id, pos[first_zero].id});
      swap(pos[first_two].val, pos[first_zero].val);

      moves.push_back({pos[first_zero].id, pos[one_idx].id});
      swap(pos[first_zero].val, pos[one_idx].val);
    }

    cout << moves.size() << "\n";
    for (auto const &move : moves) {
      cout << move.first << " " << move.second << "\n";
    }
  }

  return 0;
}
