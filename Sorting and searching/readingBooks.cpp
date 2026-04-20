// its a cses problem 

#include <bits/stdc++.h>

using namespace std;
using ll  = long long;
int main(){

    int n;
    cin >> n;
    vector<ll> a(n);

    for (int i = 0; i <n ;i++) cin >> a[i];

    ll sum = 0;
    ll maxTime = 0;

    for (int i = 0; i < n ; i++){
        sum+=a[i];

        maxTime = max(maxTime, a[i]);
    }
    cout << max(sum, 2*maxTime) << endl;
    return 0;
}