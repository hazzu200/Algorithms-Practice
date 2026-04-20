// its a cses problem 

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(){

    int n, x;
    cin >> n >> x;
    vector<ll> a(n);
    for (int i = 0; i < n ;i++) cin >> a[i];

    map<ll, int> sumCount;
    sumCount[0] = 1;
    ll ans  = 0;
    ll currSum = 0;
    for (int  i = 0; i < n ;i++){
        currSum += a[i];
        if (sumCount.find(currSum-x) != sumCount.end()){
            ans+=sumCount[currSum-x];
        }
        sumCount[currSum]++;
    }
    cout << ans << endl;
    return 0;
}