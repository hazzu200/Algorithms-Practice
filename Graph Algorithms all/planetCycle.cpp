//its a cses 
#include <bits/stdc++.h>
using namespace std;

const int N = 200000 + 5;
vector<int> tele(N);
vector<int> dist(N, 0);
vector<int> state(N, 0); // 0 = unvisited, 1 = visiting, 2 = done

void dfs(int u) {
    state[u] = 1; // visiting
    int v = tele[u];

    if (state[v] == 0) {
        dfs(v);
    }

    if (state[v] == 1) {
        // cycle found
        int cycle_length = 1;
        for (int x = tele[v]; x != v; x = tele[x])
            cycle_length++;

        // assign same length to all nodes in cycle
        dist[v] = cycle_length;
        for (int x = tele[v]; x != v; x = tele[x])
            dist[x] = cycle_length;
    }

    if (dist[u] == 0) dist[u] = dist[v] + 1; // if not part of cycle, +1 from next
    state[u] = 2; // done
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    for (int i = 1; i <= n; i++) cin >> tele[i];

    for (int i = 1; i <= n; i++) {
        if (state[i] == 0) dfs(i);
    }

    for (int i = 1; i <= n; i++) cout << dist[i] << " ";
    cout << "\n";

    return 0;
}