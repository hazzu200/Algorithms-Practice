#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 100005;
const int MAX_NODES = 40 * MAXN; // O(N log N) node allocation limit

struct Node {
  long long sum;
  int leftChild;
  int rightChild;

  Node() : sum(0), leftChild(0), rightChild(0) {}
};

Node tree[MAX_NODES];
int roots[MAXN]; // Stores the root ID for each version
int nodeCount = 0;

// Build initial tree (Version 0) on array
int build(const vector<int> &arr, int l, int r) {
  int id = ++nodeCount; // Allocate new node ID

  if (l == r) {
    tree[id].sum = arr[l];
    return id;
  }

  int mid = (l + r) / 2;
  tree[id].leftChild = build(arr, l, mid);
  tree[id].rightChild = build(arr, mid + 1, r);

  tree[id].sum = tree[tree[id].leftChild].sum + tree[tree[id].rightChild].sum;
  return id;
}

// Create a new version from prevId by updating position 'pos' to 'val'
int update(int prevId, int l, int r, int pos, int val) {
  int id = ++nodeCount;    // 1. Allocate new node ID for new version
  tree[id] = tree[prevId]; // 2. Copy old node data & pointers

  if (l == r) {
    tree[id].sum = val; // Leaf update
    return id;
  }

  int mid = (l + r) / 2;
  if (pos <= mid) {
    // Create new left child branch, right child remains pointing to prevId's
    // right child
    tree[id].leftChild = update(tree[prevId].leftChild, l, mid, pos, val);
  } else {
    // Create new right child branch, left child remains pointing to prevId's
    // left child
    tree[id].rightChild = update(tree[prevId].rightChild, mid + 1, r, pos, val);
  }

  // Pull merged sum
  tree[id].sum = tree[tree[id].leftChild].sum + tree[tree[id].rightChild].sum;
  return id;
}

// Query range sum [ql, qr] on a specific tree version (versionRootId)
long long query(int versionRootId, int l, int r, int ql, int qr) {
  if (qr < l || ql > r || versionRootId == 0) {
    return 0;
  }
  if (ql <= l && qr >= r) {
    return tree[versionRootId].sum;
  }

  int mid = (l + r) / 2;
  return query(tree[versionRootId].leftChild, l, mid, ql, qr) +
         query(tree[versionRootId].rightChild, mid + 1, r, ql, qr);
}

int main() {
  int n = 5;
  vector<int> arr = {0, 1, 2, 3, 4, 5}; // 1-based indexing: [1, 2, 3, 4, 5]

  // Version 0: Initial Array [1, 2, 3, 4, 5]
  roots[0] = build(arr, 1, n);

  // Version 1: Set index 3 to 100 -> Array becomes [1, 2, 100, 4, 5]
  roots[1] = update(roots[0], 1, n, 3, 100);

  // Version 2: Set index 1 to 50 on Version 1 -> Array becomes [50, 2, 100, 4,
  // 5]
  roots[2] = update(roots[1], 1, n, 1, 50);

  // Query Version 0 sum of range [1, 3] -> 1 + 2 + 3 = 6
  cout << "Version 0 sum [1, 3]: " << query(roots[0], 1, n, 1, 3) << "\n";

  // Query Version 1 sum of range [1, 3] -> 1 + 2 + 100 = 103
  cout << "Version 1 sum [1, 3]: " << query(roots[1], 1, n, 1, 3) << "\n";

  // Query Version 2 sum of range [1, 3] -> 50 + 2 + 100 = 152
  cout << "Version 2 sum [1, 3]: " << query(roots[2], 1, n, 1, 3) << "\n";

  return 0;
}
