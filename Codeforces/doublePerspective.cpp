#include <bits/stdc++.h>

using namespace std;

void solve(){
    int n;
    cin >> n;
    int a[n] , b[n];
    for (int i = 1; i <= n ;i++){
        cin >> a[i] >> b[i];
    }
    vector<int> target(n+4,1) , ans;
    for (int i = 1 ; i <= n; i++){
        for (int j = 1 ; j <= n ;j++){
            if (j == i) continue;
            if (a[j] <= a[i] && b[i] <= b[j]) target[i] = 0;
        }
        if (target[i]) ans.push_back(i);
    }

    cout << ans.size() << "\n";
    for (int x : ans) cout << x << " ";
    cout << "\n";
    return;
}


int main(){
    int t;
    cin >> t;
    while (t--){
        solve();
    }
}