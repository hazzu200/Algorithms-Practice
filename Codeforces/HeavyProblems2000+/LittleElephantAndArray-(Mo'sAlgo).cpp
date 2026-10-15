#include <bits/stdc++.h>

using namespace std;

struct Query {
  int l, r, id;
};

const int MAXN = 100005;

int n, m;
int a[MAXN];
int freq[MAXN];
int currentAnswer = 0;
int B;
bool compare(const Query &q1, const Query &q2) {
  int block1 = q1.l / B;
  int block2 = q2.l / B;
  if (block1 != block2) {
    return block1 < block2;
  }

  return (block1 & 1) ? q1.r < q2.r : q1.r > q2.r;
}
void addElement(int x) {

  if (x > n)
    return;
  if (freq[x] == x)
    currentAnswer--;
  freq[x]++;
  if (freq[x] == x)
    currentAnswer++;
}
void removeElement(int x) {
  if (x > n)
    return;
  if (freq[x] == x)
    currentAnswer--;
  freq[x]--;
  if (freq[x] == x)
    currentAnswer++;
}

int main() {
  cin >> n;
  cin >> m;
  B = max(1, (int)sqrt(n));
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  vector<Query> queries(m);
  for (int i = 0; i < m; i++) {
    cin >> queries[i].l >> queries[i].r;
    queries[i].id = i;
  }

  sort(queries.begin(), queries.end(), compare);

  vector<int> ans(m);

  int L = 1;
  int R = 0;

  for (int i = 0; i < m; i++) {
    int qL = queries[i].l;
    int qR = queries[i].r;

    while (L > qL) {
      L--;
      addElement(a[L]);
    }
    while (R < qR) {
      R++;
      addElement(a[R]);
    }
    while (L < qL) {
      removeElement(a[L]);
      L++;
    }
    while (R > qR) {
      removeElement(a[R]);
      R--;
    }

    ans[queries[i].id] = currentAnswer;
  }

  for (int i = 0; i < m; i++)
    cout << ans[i] << "\n";
}
