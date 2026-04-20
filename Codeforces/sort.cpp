#include <bits/stdc++.h>
using namespace std;

void solve(){
    int n , q;
    cin >> n >> q;
    
    int pre1[n+1][26];
    int pre2[n+1][26];
    memset(pre1, 0, sizeof(pre1));
    memset(pre2, 0 , sizeof(pre2));

    for (int i  = 1 ; i <= n ;i++){
        char c; 
        cin >> c;
        pre1[i][c-'a']++;

        for (int j  =0 ; j < 26 ; j++){
            pre1[i][j] += pre1[i-1][j];
        }

    }
    for (int i  = 1 ; i <= n ;i++){
        char c; 
        cin >> c;
        pre2[i][c-'a']++;

        for (int j  =0 ; j < 26 ; j++){
            pre2[i][j] += pre2[i-1][j];
        }

    }
    while (q--){
        int l , r;
        cin >> l >> r;
        int diff = 0;

        for (int i = 0 ; i < 26 ; i++){
            int v1 = pre1[r][i] - pre1[l-1][i];
            int v2 = pre2[r][i] - pre2[l-1][i];
            diff+= abs(v1-v2);
        }
        cout << diff/2 << "\n";
    }

}

int main(){
    int t;
    cin >> t;
    while(t--){
        solve();
    }
}