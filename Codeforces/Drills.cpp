#include <bits/stdc++.h>

using namespace std;
struct Query {
  int l, r, id;
};

const int BLOCK = 320;

bool cmp(const Query &a, const Query &b) {
  int blockA = a.l / BLOCK;
  int blockB = b.l / BLOCK;

  if (blockA != blockB) {
    return blockA < blockB;
  }

  if (blockA & 1) {
    return a.r < b.r;
  }

  return a.r > b.r;
}

struct MoAlgo {
  vector<long long> answers;
  long long curr;

  MoAlgo(int q) {
    answers.assign(q, 0);
    curr = 0;
  }

  void add(int idx) {};
  void remove(int idx) {};

  void process(vector<Query> &queries) {
    sort(queries.begin(), queries.end(), cmp);

    int currL = 0;
    int currR = -1;

    for (const auto &q : queries) {
      while (currL > q.l) {
        currL--;
        add(currL);
      }
      while (currR < q.r) {
        currR++;
        add(currR);
      }

      while (currL < q.l) {
        remove(currL);
        currL++;
      }
      while (currR > q.r) {
        remove(currR);
        currR--;
      }

      answers[q.id] = curr;
    }
  }
}
