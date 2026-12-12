#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;

  if (n == 1) {
    cout << "1\n";
    return 0;
  }
  if (n == 2 || n == 3) {
    cout << "NO SOLUTION\n";
    return 0;
  }
  if (n == 4) {
    cout << "2 4 1 3\n";
    return 0;
  }

  int off = 0;
  while (n - off > 9) {
    cout << off + 1 << " " << off + 3 << " " << off + 5 << " " << off + 2 << " "
         << off + 4 << " ";
    off += 5;
  }

  int rem = n - off;
  vector<int> tail;
  if (rem == 5)
    tail = {1, 3, 5, 2, 4};
  else if (rem == 6)
    tail = {1, 3, 5, 2, 4, 6};
  else if (rem == 7)
    tail = {1, 3, 5, 2, 6, 4, 7};
  else if (rem == 8)
    tail = {1, 3, 5, 2, 6, 8, 4, 7};
  else if (rem == 9)
    tail = {1, 3, 5, 2, 4, 7, 9, 6, 8};

  for (int v : tail)
    cout << off + v << " ";
  cout << "\n";
  return 0;
}
