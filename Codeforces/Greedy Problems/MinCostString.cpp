#include <bits/stdc++.h>

using namespace std;

int main() {
  int n, k;
  cin >> n >> k;

  string masterBlock = "";

  for (int i = 0; i < k; i++) {
    masterBlock += (char)('a' + i);
    for (int j = i + 1; j < k; j++) {
      masterBlock += (char)('a' + i);
      masterBlock += (char)('a' + j);
    }
  }

  for (int i = 0; i < n; i++) {
    cout << masterBlock[i % masterBlock.length()];
  }
  cout << "\n";
}
