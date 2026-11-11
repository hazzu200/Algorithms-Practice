#include <iostream>
#include <numeric>
#include <vector>

using namespace std;

struct DSU {
  vector<int> parent;
  DSU(int n) {
    parent.resize(2 * n + 1);
    iota(parent.begin(), parent.end(), 0);
  }
  int find_set(int v) {
    if (v == parent[v])
      return v;
    return parent[v] = find_set(parent[v]);
  }
  void union_sets(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a != b)
      parent[a] = b;
  }
  bool same_set(int a, int b) { return find_set(a) == find_set(b); }
};

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n, q;
  if (!(cin >> n >> q))
    return 0;

  DSU dsu(n);

  while (q--) {
    char type;
    int a, b;
    cin >> type >> a >> b;

    if (type == 'A') {
      dsu.union_sets(a, b + n);
      dsu.union_sets(a + n, b);
    } else if (type == 'R') {
      dsu.union_sets(a, b);
      dsu.union_sets(a + n, b + n);
    } else if (type == 'Q') {
      if (dsu.same_set(a, b)) {
        cout << "R\n";
      } else if (dsu.same_set(a, b + n)) {
        cout << "A\n";
      } else {
        cout << "?\n";
      }
    }
  }

  return 0;
}
