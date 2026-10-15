#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200005;
int bitTree[MAXN];

int maxRank;

void add(int val, int rank) {
  for (; rank <= maxRank; rank += rank & -rank) {
    bitTree[rank] += val;
  }
}

int getSum(int rank) {
  int totalSum = 0;
  for (; rank > 0; rank -= rank & -rank) {
    totalSum += bitTree[rank];
  }
  return totalSum;
}

int findKth(int k) {
  int low = 1, high = maxRank;
  int ans = -1;
  while (low <= high) {
    int mid = low + (high - low) / 2;
    if (getSum(mid) >= k) {
      ans = mid;
      high = mid - 1;
    } else {
      low = mid + 1;
    }
  }

  return ans;
}
