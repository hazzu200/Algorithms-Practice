#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

struct Node {
  int pref;
  int suff;
  int maxStreak;
  int len;
  int leftChild;
  int rightChild;

  Node() {
    pref = 0;
    suff = 0;
    maxStreak = 0;
    len = 0;
    leftChild = 0;
    rightChild = 0;
  }

  Node(int val) {
    pref = val;
    suff = val;
    maxStreak = val;
    len = 1;
    leftChild = 0;
    rightChild = 0;
  }
};

Node tree[4000005];
int roots[100005];
int nodeCount = 0;

Node mergeNodes(const Node &leftNode, const Node &rightNode) {
  if (leftNode.len == 0)
    return rightNode;
  if (rightNode.len == 0)
    return leftNode;

  Node res;
  res.len = leftNode.len + rightNode.len;

  if (leftNode.pref == leftNode.len) {
    res.pref = leftNode.len + rightNode.pref;
  } else {
    res.pref = leftNode.pref;
  }

  if (rightNode.suff == rightNode.len) {
    res.suff = rightNode.len + leftNode.suff;
  } else {
    res.suff = rightNode.suff;
  }

  res.maxStreak = max({leftNode.maxStreak, rightNode.maxStreak,
                       leftNode.suff + rightNode.pref});
  return res;
}

void pull(int id) {
  int lId = tree[id].leftChild;
  int rId = tree[id].rightChild;
  Node merged = mergeNodes(tree[lId], tree[rId]);
  merged.leftChild = lId;
  merged.rightChild = rId;
  tree[id] = merged;
}

int build(int l, int r) {
  int id = ++nodeCount;
  if (l == r) {
    tree[id] = Node(0);
    return id;
  }
  int mid = (l + r) / 2;
  tree[id].leftChild = build(l, mid);
  tree[id].rightChild = build(mid + 1, r);
  pull(id);
  return id;
}

int update(int prevId, int l, int r, int pos, int val) {
  int id = ++nodeCount;
  tree[id] = tree[prevId];

  if (l == r) {
    tree[id].pref = val;
    tree[id].suff = val;
    tree[id].maxStreak = val;
    tree[id].len = 1;
    return id;
  }

  int mid = (l + r) / 2;
  if (pos <= mid) {
    tree[id].leftChild = update(tree[prevId].leftChild, l, mid, pos, val);
  } else {
    tree[id].rightChild = update(tree[prevId].rightChild, mid + 1, r, pos, val);
  }

  pull(id);
  return id;
}

Node query(int id, int l, int r, int ql, int qr) {
  if (qr < l || ql > r || id == 0) {
    return Node();
  }
  if (ql <= l && qr >= r) {
    return tree[id];
  }
  int mid = (l + r) / 2;
  return mergeNodes(query(tree[id].leftChild, l, mid, ql, qr),
                    query(tree[id].rightChild, mid + 1, r, ql, qr));
}

struct Panel {
  int height;
  int index;
};

bool comparePanels(const Panel &a, const Panel &b) {
  return a.height > b.height;
}

Panel sortedPanels[100005];

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n;
  if (!(cin >> n))
    return 0;

  for (int i = 1; i <= n; i++) {
    cin >> sortedPanels[i - 1].height;
    sortedPanels[i - 1].index = i;
  }

  sort(sortedPanels, sortedPanels + n, comparePanels);

  roots[0] = build(1, n);

  for (int i = 1; i <= n; i++) {
    roots[i] = update(roots[i - 1], 1, n, sortedPanels[i - 1].index, 1);
  }

  int q;
  cin >> q;

  for (int i = 0; i < q; i++) {
    int l, r, w;
    cin >> l >> r >> w;

    int low = 1;
    int high = n;
    int ans = 0;

    while (low <= high) {
      int mid = (low + high) / 2;
      Node res = query(roots[mid], 1, n, l, r);

      if (res.maxStreak >= w) {
        ans = sortedPanels[mid - 1].height;
        high = mid - 1;
      } else {
        low = mid + 1;
      }
    }

    cout << ans << "\n";
  }

  return 0;
}
