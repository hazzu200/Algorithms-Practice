#include <bits/stdc++.h>

using namespace std;
void solve(){
    int n;
    cin >> n;
    int a[n+1];
    for (int i = 1 ; i<= n;i++) cin >> a[i];
    for (int i = n/2 ; i >= 1; i--){
        if (a[i] == a[i+1] || a[n-i] == a[n-i+1]){
            swap(a[i], a[n-i+1]);
        }
    }
    long long ans = 0;
    for (int i = 1; i < n;i++){
        ans += (a[i] == a[i+1]);
    }
    cout << ans << endl;
    return;
}
int main(){
    int t;
    cin >> t;
    while (t--){
        solve();
    }
}