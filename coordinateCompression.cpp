#include <bits/stdc++.h>

using namespace std;

vector<int> uniqVals;

void buildCoorindate(const vector<int> &rawArray) {
  uniqVals = rawArray;
  sort(uniqVals.begin(), uniqVals.end());

  uniqVals.erase(unique(uniqVals.begin(), uniqVals.end()), uniqVals.end());
}

int getRank(int val) {
  return lower_bound(uniqVals.begin(), uniqVals.end(), val) - uniqVals.begin() +
         1;
}
int getOriginal(int rank) { return uniqVals[rank - 1]; }

int getMaxRank() { return uniqVals.size(); }
