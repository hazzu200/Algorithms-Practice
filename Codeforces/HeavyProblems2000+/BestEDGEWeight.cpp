#include <bits/stdc++.h>

using namespace std;

const int INF = 2e9 + 7;
const int MAXN = 200005;

struct Edge {
  int u, v, w, id;
  bool isMST = false;
  bool operator<(const Edge &other) const { return w < other.w; }
};

struct AdjEdge {
  int to, w, id;
};

vector<Edge> edges;
vector<AdjEdge> adj[MAXN];
int ans[MAXN];
int n, m;

int dsuParent[MAXN];
int findSet(int v) {
  return v == dsuParent[v] ? v : dsuParent[v] = findSet(dsuParent[v]);
}
void unionSets(int a, int b) { dsuParent[findSet(a)] = findSet(b); }

int sz[MAXN], depth[MAXN], parentNode[MAXN], heavy[MAXN], head[MAXN];
int inTime[MAXN], timer = 0;
int nodeEdgeWeight[MAXN];
int nodeEdgeId[MAXN];
vector<int> flattenedWeights;

struct LazySegTree {
  int size;
  vector<int> treeMax;
  vector<int> lazyMin;
  vector<int> finalLazyValues;

  LazySegTree(int sz) {
    size = sz;
    treeMax.assign(4 * size, 0);
    lazyMin.assign(4 * size, INF);
    finalLazyValues.assign(size + 1, INF);
  }

  void push(int id, int l, int r) {
    if (lazyMin[id] != INF) {
      lazyMin[id << 1] = min(lazyMin[id << 1], lazyMin[id]);
      lazyMin[id << 1 | 1] = min(lazyMin[id << 1 | 1], lazyMin[id]);
      lazyMin[id] = INF;
    }
  }

  void build(int id, int l, int r, const vector<int> &a) {
    if (l == r) {
      treeMax[id] = a[l];
      return;
    }
    int mid = (l + r) >> 1;
    build(id << 1, l, mid, a);
    build(id << 1 | 1, mid + 1, r, a);
    treeMax[id] = max(treeMax[id << 1], treeMax[id << 1 | 1]);
  }

  void updateMin(int id, int l, int r, int ql, int qr, int val) {
    if (qr < l || r < ql)
      return;
    if (ql <= l && r <= qr) {
      lazyMin[id] = min(lazyMin[id], val);
      return;
    }
    push(id, l, r);
    int mid = (l + r) >> 1;
    updateMin(id << 1, l, mid, ql, qr, val);
    updateMin(id << 1 | 1, mid + 1, r, ql, qr, val);
  }

  int queryMax(int id, int l, int r, int ql, int qr) {
    if (qr < l || r < ql)
      return 0;
    if (ql <= l && r <= qr)
      return treeMax[id];

    push(id, l, r);
    int mid = (l + r) >> 1;
    return max(queryMax(id << 1, l, mid, ql, qr),
               queryMax(id << 1 | 1, mid + 1, r, ql, qr));
  }

  void finalizeLazy(int id, int l, int r) {
    if (l == r) {
      finalLazyValues[l] = lazyMin[id];
      return;
    }
    push(id, l, r);
    int mid = (l + r) >> 1;
    finalizeLazy(id << 1, l, mid);
    finalizeLazy(id << 1 | 1, mid + 1, r);
  }
};

LazySegTree *segTree;

// --- DFS 1: Subtree Sizes & Heavy Child ---
void dfsSize(int v, int p = 0, int d = 0) {
  sz[v] = 1;
  parentNode[v] = p;
  depth[v] = d;
  heavy[v] = -1;
  int maxSub = 0;

  for (auto &edge : adj[v]) {
    int to = edge.to;
    if (to != p) {
      nodeEdgeWeight[to] = edge.w;
      nodeEdgeId[to] = edge.id;
      dfsSize(to, v, d + 1);
      sz[v] += sz[to];
      if (sz[to] > maxSub) {
        maxSub = sz[to];
        heavy[v] = to;
      }
    }
  }
}

// --- DFS 2: HLD Elevators ---
void dfsHLD(int v, int p, int currentHead) {
  head[v] = currentHead;
  inTime[v] = ++timer;
  flattenedWeights[timer] = nodeEdgeWeight[v];

  if (heavy[v] != -1) {
    dfsHLD(heavy[v], v, currentHead);
  }

  for (auto &edge : adj[v]) {
    int to = edge.to;
    if (to != p && to != heavy[v]) {
      dfsHLD(to, v, to);
    }
  }
}

// --- HLD PATH OPERATIONS ---
int queryPathMax(int u, int v) {
  int res = 0;
  while (head[u] != head[v]) {
    if (depth[head[u]] < depth[head[v]])
      swap(u, v);
    res = max(res, segTree->queryMax(1, 1, n, inTime[head[u]], inTime[u]));
    u = parentNode[head[u]];
  }
  if (depth[u] > depth[v])
    swap(u, v);
  if (inTime[u] + 1 <= inTime[v]) {
    res = max(res, segTree->queryMax(1, 1, n, inTime[u] + 1, inTime[v]));
  }
  return res;
}

void updatePathMin(int u, int v, int val) {
  while (head[u] != head[v]) {
    if (depth[head[u]] < depth[head[v]])
      swap(u, v);
    segTree->updateMin(1, 1, n, inTime[head[u]], inTime[u], val);
    u = parentNode[head[u]];
  }
  if (depth[u] > depth[v])
    swap(u, v);
  if (inTime[u] + 1 <= inTime[v]) {
    segTree->updateMin(1, 1, n, inTime[u] + 1, inTime[v], val);
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  cin >> n >> m;
  edges.resize(m);
  for (int i = 0; i < m; i++) {
    cin >> edges[i].u >> edges[i].v >> edges[i].w;
    edges[i].id = i;
  }

  // 1. Kruskal's MST
  for (int i = 1; i <= n; i++)
    dsuParent[i] = i;

  vector<Edge> sortedEdges = edges;
  sort(sortedEdges.begin(), sortedEdges.end());

  for (auto &e : sortedEdges) {
    if (findSet(e.u) != findSet(e.v)) {
      unionSets(e.u, e.v);
      edges[e.id].isMST = true;
      adj[e.u].push_back({e.v, e.w, e.id});
      adj[e.v].push_back({e.u, e.w, e.id});
    }
  }

  // 2. Build HLD & SegTree
  flattenedWeights.assign(n + 1, 0);
  dfsSize(1);
  dfsHLD(1, 0, 1);

  segTree = new LazySegTree(n);
  segTree->build(1, 1, n, flattenedWeights);

  // 3. Process External Edges
  for (auto &e : edges) {
    if (!e.isMST) {
      int cycleMax = queryPathMax(e.u, e.v);
      ans[e.id] = cycleMax - 1;
      updatePathMin(e.u, e.v, e.w);
    }
  }

  // 4. Finalize Internal Edges
  segTree->finalizeLazy(1, 1, n);

  for (int i = 2; i <= n; i++) {
    int edgeId = nodeEdgeId[i];
    int bestReplacement = segTree->finalLazyValues[inTime[i]];

    if (bestReplacement == INF)
      ans[edgeId] = -1;
    else
      ans[edgeId] = bestReplacement - 1;
  }

  // 5. Output
  for (int i = 0; i < m; i++)
    cout << ans[i] << " ";
  cout << "\n";

  delete segTree;
  return 0;
}
