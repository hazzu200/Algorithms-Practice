#include <bits/stdc++.h>
using namespace std;

void solve(){
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n ;i++){
        cin >> a[i];
        a[i]--;
    }

    set<int> b;
    for (int i = 0; i < n ;i++){
        int d;
        cin >> d;
        d--;
        while(b.find(d) == b.end()){
            b.insert(d);
            d = a[d];
        }
        cout << b.size() << "\n";
    }
    return ;
}


int main(){
    int t;
    cin >> t;
    while(t--){
        solve();
    }
}