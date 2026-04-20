#include <iostream>
#include <cassert>
#include <vector>
#include <algorithm>
#include <queue>
 
#define debug(x) #x << " = " << x << '\n'
 
using ll = long long;
#define YES std::cout << "YES\n"
#define NO std::cout << "NO\n"
 
struct Edge {
  int u, v, x, y;
};
 
void solve() {
  int n;
  std::cin >> n;
 
  std::vector<int> deg(n, 0);
  std::vector<std::vector<int>> g(n);
  std::vector<std::vector<int>> gg(n);
 
  std::vector<Edge> e(n - 1);
 
  for (auto &[u, v, x, y] : e) {
    std::cin >> u >> v >> x >> y;
    u--, v--;
    if (x > y) {
      g[u].push_back(v);
      gg[v].push_back(u);
      deg[u]++;
    } else {
      g[v].push_back(u);
      gg[u].push_back(v);
      deg[v]++;
    }
  }
 
  std::queue<int> q;
  for (int i = 0; i < n; i++) {
    if (deg[i] == 0) {
      q.push(i);
    }
  }
 
  std::vector<int> p(n);
 
  for (int i = 1; i <= n; i++) {
    int u = q.front();
    p[u] = i;
    q.pop();
 
    for (const auto &v : gg[u]) {
      deg[v]--;
      if (deg[v] == 0) {
        q.push(v);
      }
    }
  }
  
  for (auto [u, v, x, y] : e) {
    if (x > y) {
      assert(p[u] > p[v]);
    } else if (x < y) {
      assert(p[u] < p[v]);
    }
  }
 
  for (int x : p) {
    std::cout << x << ' ';
  }
}
 

int main(){
    int t;
    std::cin >> t;
    while (t--)
    {
        /* code */
        solve();
    }
    

}