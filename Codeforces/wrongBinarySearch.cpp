#include <bits/stdc++.h>

using namespace std;

void solve(){
    int n;
    cin >> n;
    string s;
    cin >> s;
    vector<int> p;

    int l = 0; 
    for (int i = 0; i < n ;i++){
        p.push_back(i+1);
    }
    while (l < n){
        if (s[l] == '1'){
            l+=1;
            continue;
        }
        int r = l;
        while (r+1 < n && s[r+1] == '0'){
            r+=1;
        }
        if (r-l+1 == 1){
            cout << "NO" << "\n";
            return;
        }
        for (int i = l ; i < r; i++){
            p[i] = i+2;
        }
        p[r] = l+1;
        l = r+1;
    }

    cout << "YES" << "\n";
    for (int v : p ){
        cout << v << " ";
    }
    cout << "\n";
}

int main(){

    int t;
    cin >> t;
    while (t--){
        solve();
    }
}