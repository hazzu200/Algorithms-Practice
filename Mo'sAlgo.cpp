#include <bits/stdc++.h>
using namespace std;

struct Query {
  int l, r, id;
};

const int BLOCK_SIZE = 320;

bool cmp(const Query &a, const Query &b) {
  int block_a = a.l / BLOCK_SIZE;
  int block_b = b.l / BLOCK_SIZE;
  if (block_a != block_b) {
    return block_a < block_b;
  }
  if (block_a & 1) {
    return a.r < b.r;
  }
  return a.r > b.r;
}

struct MoAlgo {
  vector<long long> answers;
  long long current_ans;

  MoAlgo(int q) {
    answers.assign(q, 0);
    current_ans = 0;
  }

  void add(int idx) {}

  void remove(int idx) {}

  void process(vector<Query> &queries) {
    sort(queries.begin(), queries.end(), cmp);

    int curr_l = 0;
    int curr_r = -1;

    for (const auto &q : queries) {
      while (curr_l > q.l) {
        curr_l--;
        add(curr_l);
      }
      while (curr_r < q.r) {
        curr_r++;
        add(curr_r);
      }
      while (curr_l < q.l) {
        remove(curr_l);
        curr_l++;
      }
      while (curr_r > q.r) {
        remove(curr_r);
        curr_r--;
      }

      answers[q.id] = current_ans;
    }
  }
};
