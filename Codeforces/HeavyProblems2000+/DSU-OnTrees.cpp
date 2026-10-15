#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 200005;
vector<int> adj[MAXN];

// Tree properties
int color[MAXN];
int sz[MAXN];
int heavy[MAXN]; // Stores the heavy child for each node

// The Global Whiteboard
int cnt[MAXN];           // cnt[c] = frequency of color c on the board
int distinct_colors = 0; // Running total of unique colors on the board
int ans[MAXN];           // Final answers for each node

// A global flag to tell our add() function to ignore the heavy branch
int big_child = -1;

// --- PASS 1: The Surveyor ---
void dfs_size(int u, int p) {
  sz[u] = 1;
  int max_sub_size = 0;
  heavy[u] = -1; // No heavy child initially

  for (int v : adj[u]) {
    if (v != p) {
      dfs_size(v, u);
      sz[u] += sz[v];

      // If this child is the biggest we've seen, it becomes the heavy child
      if (sz[v] > max_sub_size) {
        max_sub_size = sz[v];
        heavy[u] = v;
      }
    }
  }
}

// --- HELPER: Modify the Whiteboard ---
// Adds or removes a subtree from the whiteboard.
// MAGIC TRICK: It explicitly ignores the 'big_child' branch so we don't
// double-count it.
void modify_board(int u, int p, int val) {
  cnt[color[u]] += val;

  // Maintain the running count of distinct colors in O(1)
  if (val == 1 && cnt[color[u]] == 1)
    distinct_colors++;
  if (val == -1 && cnt[color[u]] == 0)
    distinct_colors--;

  for (int v : adj[u]) {
    // Skip the parent AND the heavy child's branch
    if (v != p && v != big_child) {
      modify_board(v, u, val);
    }
  }
}

// --- PASS 2: The Worker (Sack Trick) ---
void dfs_sack(int u, int p, bool keep) {
  // 1. Process all LIGHT children first. Set keep = false so the board wipes.
  for (int v : adj[u]) {
    if (v != p && v != heavy[u]) {
      dfs_sack(v, u, false);
    }
  }

  // 2. Process the HEAVY child. Set keep = true so its data stays on the board.
  if (heavy[u] != -1) {
    dfs_sack(heavy[u], u, true);

    // Protect the heavy child's branch from being re-added in step 3
    big_child = heavy[u];
  }

  // 3. Re-add the light children and the current node (u) to the board.
  // modify_board will safely ignore the big_child branch we protected above.
  modify_board(u, p, 1);

  // The whiteboard now perfectly represents u's entire subtree. Record the
  // answer!
  ans[u] = distinct_colors;

  // 4. Cleanup: Remove the protection
  big_child = -1;

  // 5. If this node (u) is a light child of its parent, WIPE THE BOARD.
  if (!keep) {
    modify_board(u, p, -1);
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n;
  if (!(cin >> n))
    return 0;

  for (int i = 1; i <= n; i++)
    cin >> color[i];

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  dfs_size(1, 0);
  dfs_sack(1, 0, true); // Root is technically kept (though it doesn't matter)

  for (int i = 1; i <= n; i++) {
    cout << ans[i] << (i == n ? "" : " ");
  }
  cout << "\n";

  return 0;
}
