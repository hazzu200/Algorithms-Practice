#include <bits/stdc++.h>


using namespace std;

int main(){

    int n;
    cin >> n;

    vector<int> a(n+1);
    vector<long long> prefix(n+1, 0);
    for (int i = 1; i <= n ;i++){
        
        int x;
        cin >> x;
        a[i] = x;
        prefix[i] = prefix[i-1] + x;
    }
    sort(a.begin(), a.end());
    vector<int> b(a.begin(), a.end());

    vector<long long> prefixB(n+1,0);

    for (int i = 1; i <= n ;i++){
        int x = b[i];
        prefixB[i] = prefixB[i-1] + x;
    }

    int m;
    cin >> m;
    while(m--){
        int t, l , r;
        cin >> t >> l >> r ;
        if (t == 2){
            cout << prefixB[r] - prefixB[l-1] << "\n";
        }else{
            cout << prefix[r] - prefix[l-1] << "\n";
        }
    }
    return 0;
}