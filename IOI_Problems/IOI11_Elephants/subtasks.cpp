#include <set>
#include <vector>

using namespace std;

int nVal, lVal;
vector<int> pos;
multiset<int> sortedPos;

void init(int N, int L, int X[]) {
  nVal = N;
  lVal = L;
  pos.resize(N);
  for (int i = 0; i < N; i++) {
    pos[i] = X[i];
    sortedPos.insert(X[i]);
  }
}

int update(int i, int y) {
  sortedPos.erase(sortedPos.find(pos[i]));
  pos[i] = y;
  sortedPos.insert(y);

  int cameras = 0;
  auto it = sortedPos.begin();

  while (it != sortedPos.end()) {
    cameras++;
    it = sortedPos.upper_bound(*it + lVal);
  }

  return cameras;
}
