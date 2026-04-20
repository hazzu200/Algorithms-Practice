// its a cses problem 

#include <bits/stdc++.h>

using namespace std;

int main(){
    int n, m;

    cin >> n >> m;

    vector<long long> c(n);
    vector<long long> p(m);

    for (int i = 0; i < n ;i++) cin >> c[i];
    for (int i = 0; i < m ; i++) cin>> p[i];

    sort(c.begin(), c.end());
    multiset<long long> cSet (c.begin(), c.end());
    for (int i =0 ; i < m ;i++){
        auto it  = cSet.upper_bound(p[i]);
        if (it == cSet.begin()){
            cout << -1 << endl;
        }else{
            it--;
            cout << *it << endl;
            cSet.erase(it);
        }
        
    
    }
    return 0;
}