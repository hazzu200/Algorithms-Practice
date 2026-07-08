#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n;
  if (!(cin >> n))
    return 0;

  vector<double> a(n);
  vector<int> b(n);
  long long sum = 0;

  for (int i = 0; i < n; i++) {
    cin >> a[i];
    b[i] = floor(a[i]);
    sum += b[i];
  }

  long long delta = -sum;

  for (int i = 0; i < n; i++) {
    if (delta > 0 && (a[i] - b[i]) > 1e-6) {
      b[i]++;
      delta--;
    }
    cout << b[i] << "\n";
  }

  return 0;
}
