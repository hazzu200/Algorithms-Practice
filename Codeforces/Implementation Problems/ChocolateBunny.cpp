#include <bits/stdc++.h>
using namespace std;

int main() {
  int n;
  cin >> n;
  int ans[n + 1];
  int king = 1;
  for (int i = 2; i <= n; i++) {
    cout << "?" << " " << king << " " << i << endl;
    int x;
    cin >> x;
    cout << "?" << " " << i << " " << king << endl;
    int y;
    cin >> y;

    if (x > y) {
      ans[king] = x;
      king = i;
    } else {
      ans[i] = y;
    }
  }

  ans[king] = n;
  cout << "!" << " ";
  for (int i = 1; i <= n; i++) {
    cout << ans[i] << " ";
  }
  cout << endl;
}
