#include <iostream>
#include <vector>

using namespace std;

struct Node {
  int sum;
  int l, r;
};

Node tree[15000000];
int nodecnt = 0;

int root[105];
int ans[200005];

int newnode() {
  tree[++nodecnt] = {0, 0, 0};
  return nodecnt;
}

void insert(int &curr, int ss, int se, int pos) {
  if (!curr)
    curr = newnode();
  tree[curr].sum++;

  if (ss == se)
    return;

  int mid = ss + (se - ss) / 2;
  if (pos <= mid)
    insert(tree[curr].l, ss, mid, pos);
  else
    insert(tree[curr].r, mid + 1, se, pos);
}

int merge(int L, int R) {
  if (!L)
    return R;
  if (!R)
    return L;

  tree[L].sum += tree[R].sum;
  tree[L].l = merge(tree[L].l, tree[R].l);
  tree[L].r = merge(tree[L].r, tree[R].r);

  return L;
}

int split(int &curr, int ss, int se, int qs, int qe) {
  if (!curr || qs > se || qe < ss)
    return 0;

  if (qs <= ss && se <= qe) {
    int extracted = curr;
    curr = 0;
    return extracted;
  }

  int extracted = newnode();
  int mid = ss + (se - ss) / 2;

  tree[extracted].l = split(tree[curr].l, ss, mid, qs, qe);
  tree[extracted].r = split(tree[curr].r, mid + 1, se, qs, qe);

  tree[curr].sum = tree[tree[curr].l].sum + tree[tree[curr].r].sum;
  tree[extracted].sum =
      tree[tree[extracted].l].sum + tree[tree[extracted].r].sum;

  if (tree[curr].sum == 0)
    curr = 0;

  return extracted;
}

void dfs(int curr, int ss, int se, int value) {
  if (!curr)
    return;

  if (ss == se) {
    ans[ss] = value;
    return;
  }

  int mid = ss + (se - ss) / 2;
  dfs(tree[curr].l, ss, mid, value);
  dfs(tree[curr].r, mid + 1, se, value);
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n;
  if (!(cin >> n))
    return 0;

  for (int i = 1; i <= n; i++) {
    int val;
    cin >> val;
    insert(root[val], 1, n, i);
  }

  int q;
  cin >> q;

  while (q--) {
    int l, r, x, y;
    cin >> l >> r >> x >> y;

    if (x == y)
      continue;

    int rippedchunk = split(root[x], 1, n, l, r);
    root[y] = merge(root[y], rippedchunk);
  }

  for (int v = 1; v <= 100; v++) {
    dfs(root[v], 1, n, v);
  }

  for (int i = 1; i <= n; i++) {
    cout << ans[i] << (i == n ? "" : " ");
  }
  cout << "\n";

  return 0;
}
