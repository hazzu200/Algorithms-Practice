#include <bits/stdc++.h>

using namespace std;

void solve(){
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n ;i++){
        cin >> a[i];
    }
    int mx = 0;
    sort(a.begin(), a.end());
    for (int i = 0; i < n; i+=2){
        if (max(mx,a[i]) != max(mx,a[i+1])){
            cout << "NO" << "\n";
            return;
        }
        mx = max(mx, a[i])+1;

    }
    cout << "YES" << "\n";
    return;
}


int main(){
    int t;
    cin >> t;
    while (t--){
        solve();
    }
}