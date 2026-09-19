#include <bits/stdc++.h>

using namespace std;
void solve() {
  int n, m;
  cin >> n >> m;

  auto query = [&](int x, int y) -> int {
    cout << "?" << " " << x << " " << y << endl;
    int d;
    cin >> d;
    return d;
  };

  int d1 = query(1, 1);

  int r2 = min(n, 1 + d1);
  int c2 = min(m, 1 + d1);

  int d2 = query(r2, c2);
  int Ar = r2 - d2;
  int Ac = c2;

  int Br = r2;
  int Bc = c2 - d2;
  if (Ar >= 1 && Ar <= n && Ac >= 1 && Ac <= m) {
    int d3 = query(Ar, Ac);

    if (d3 == 0) {
      cout << "!" << " " << Ar << " " << Ac << endl;
      return;
    } else {
      cout << "!" << " " << Br << " " << Bc << endl;
      return;
    }
  } else {
    cout << "!" << " " << Br << " " << Bc << endl;
  }
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
