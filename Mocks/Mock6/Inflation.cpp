#include <bits/stdc++.h>
#include <unistd.h>

using namespace std;

int main() {
  int n;
  cin >> n;

  map<long long, long long> freq;
  long long z = 0;
  long long runningInflation = 0;

  for (int i = 0; i < n; i++) {
    long long x;
    cin >> x;
    freq[x]++;
    z += x;
  }

  int q;
  cin >> q;
  while (q--) {
    string type;
    cin >> type;
    if (type == "INFLATION") {
      long long x;
      cin >> x;
      runningInflation += x;
    } else {
      long long x, y;
      cin >> x >> y;

      long long originalX = x - runningInflation;
      long long originalY = y - runningInflation;

      auto it = freq.find(originalX);
      if (it != freq.end() && x != y) {
        long long q1 = it->second;
        z -= originalX * q1;
        z += originalY * q1;
        freq[originalY] += freq[originalX];
        freq.erase(it);
      }
    }
    cout << z + runningInflation * n << "\n";
  }
}
