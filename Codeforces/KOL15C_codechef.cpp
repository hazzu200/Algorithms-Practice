#include <bits/stdc++.h>

using namespace std;
const int MAXN = 100005;
const int BLOCK = 320;
long long arr[MAXN];
long long mb[BLOCK][MAXN];
int main() {
  int n, u;
  cin >> n >> u;

  for (int i = 0; i < u; i++) {
    int a, b;
    cin >> a >> b;
    if (b > n)
      continue;

    if (a >= BLOCK) {
      for (int j = b; j <= n; j += a) {
        arr[j] += 1;
      }
    }
    if (a < BLOCK) {
      mb[a][b] += 1;
    }
  }

  for (int a = 1; a < BLOCK; a++) {
    for (int i = 1; i <= n; i++) {
      if (mb[a][i] > 0) {
        arr[i] += mb[a][i];
        if (a + i <= n) {
          mb[a][i + a] += mb[a][i];
        }
      }
    }
  }

  for (int i = 1; i <= n; i++) {
    cout << arr[i] << " ";
  }

  cout << "\n";
}
