#include <bits/stdc++.h>

using namespace std;

void solve(){
    int n, m , k;
    cin >> n >> m >> k;
    string a;
    cin >> a;

    vector<int> logs;

    for (int i = 0 ; i < n ;i++){
        if (a[i] == 'L') logs.push_back(i);
    }
    logs.push_back(n+1);

    int  i = -1;
    int prevLog = 0;
    while (i < n-1){
        if (m >= logs[prevLog] - i){
            i = logs[prevLog];
        }else{
            i+=m;
            if ( i > n-1){
                cout << "YES" << "\n";
                return;
            }
            while(i < n && i < logs[prevLog]){
                if(a[i] != 'C' && k >0){
                    i++;
                    k--;
                }else{
                    cout << "NO" << "\n";
                    return;
                }
            }
        }
        prevLog++;
    }
    cout << "YES" << "\n";
}


int main(){
    int t;
    cin >> t;
    while (t--){
        solve();
    }
}