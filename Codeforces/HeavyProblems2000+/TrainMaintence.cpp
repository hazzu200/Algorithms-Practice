#include <iostream>

using namespace std;

const int MAXM = 200005;
const int B = 400;

int xVal[MAXM], yVal[MAXM];
int startDay[MAXM];
int cnt[B + 1][B + 1];
int diff[MAXM];

int main() {
  int n, m;
  cin >> n >> m;

  for (int i = 1; i <= n; i++) {
    cin >> xVal[i] >> yVal[i];
  }

  auto addTrain = [&](int k, int d) -> void {
    startDay[k] = d;
    int L = xVal[k] + yVal[k];
    if (L <= B) {
      for (int j = xVal[k]; j < L; j++) {
        cnt[L][(d + j) % L]++;
      }
    } else {
      for (int st = d + xVal[k]; st <= m; st += L) {
        diff[st]++;
        int en = st + yVal[k] - 1;
        if (en + 1 <= m)
          diff[en + 1]--;
      }
    }
  };

  auto removeTrain = [&](int k, int d) -> void {
    int td = startDay[k];
    int L = xVal[k] + yVal[k];
    if (L <= B) {
      for (int j = xVal[k]; j < L; j++) {
        cnt[L][(td + j) % L]--;
      }
    } else {
      for (int st = td + xVal[k]; st <= m; st += L) {
        int en = st + yVal[k] - 1;
        if (st >= d) {
          diff[st]--;
          if (en + 1 <= m)
            diff[en + 1]++;
        } else if (d <= en) {
          diff[d]--;
          if (en + 1 <= m)
            diff[en + 1]++;
        }
      }
    }
  };

  auto querySmall = [&](int d) -> int {
    int sum = 0;
    for (int l = 2; l <= B; l++) {
      sum += cnt[l][d % l];
    }
    return sum;
  };

  int runningLarge = 0;

  for (int d = 1; d <= m; d++) {
    int op, k;
    cin >> op >> k;

    if (op == 1)
      addTrain(k, d);
    else
      removeTrain(k, d);

    runningLarge += diff[d];
    cout << runningLarge + querySmall(d) << "\n";
  }

  return 0;
}
