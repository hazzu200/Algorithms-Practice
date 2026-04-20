// its a cses problem 

#include <bits/stdc++.h>
using namespace std;

int calculateContri(int v , vector<int>& pos){
    if (v <= 1) return 0;
    return (pos[v] < pos[v-1]) ? 1 : 0;
}

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> arr(n);
    for(int i = 0; i < n; i++) cin >> arr[i];
    // Step 1: store positions of each number
    vector<int> pos(n + 1);
    for(int i = 0; i < n; i++) {
        pos[arr[i]] = i;
    }

    // Step 2: count rounds
    int rounds = 1;  // first round always exists
    for(int i = 2; i <= n; i++) {
        if(pos[i] < pos[i - 1]) {
            // If current number is before the previous number in original array,
            // we need a new round
            rounds++;
        }
    }
    while (m--){
        int a , b;
        cin >> a >> b;
        a--;
        b--;
        if (a > b ) swap(a,b);

        int x = arr[a];
        int y = arr[b];
        set<int> affected;
        affected.insert(x);
        affected.insert(y);
        if (x < n) affected.insert(x+1);
        if (x > 1) affected.insert(x-1);
        if (y < n) affected.insert(y+1);
        if (y > 1) affected.insert(y-1);
        int oldContri = 0;
        for (int v : affected) oldContri+=calculateContri(v , pos);
        rounds -= oldContri;

        swap(arr[a], arr[b]);
        pos[x] = b;
        pos[y] = a;

        int newContri = 0;
        for (int v: affected) newContri+=calculateContri(v, pos);
        rounds+=newContri;

        cout << rounds << endl;
    }
   

    
    return 0;
}