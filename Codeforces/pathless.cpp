#include <bits/stdc++.h>

using namespace std;

void solve(){
    int n, s, x;
    cin >> n >> s;
    int a[3];
    memset(a, 0,sizeof(a));
    for (int i = 0; i < n ;i++) {cin >> x ; a[x]++;}

    if(s == a[1] + 2*a[2] || s >= a[1] + 2*a[2] + 2) {cout << -1 << "\n"; return;}
    for (int i = 0; i <     a[0] ;i++) cout << 0 << " ";
    for (int i  =0 ; i < a[2] ; i++) cout << 2 << " ";
    for (int i = 0; i < a[1] ; i++) cout << 1 << " ";
    cout << "\n";
    return;
}

int main(){

    int t;
    cin >> t;
    while(t--){
        solve();
    }
}