//its a csers problem 

#include <bits/stdc++.h>

using namespace std;

using ll =  long long ;

int main(){
    int n, k;
    cin >> n >> k;
    vector<pair<ll,ll>> a(n);
    for (int i = 0 ; i <n ; i++){
        ll x, y;
        cin >> x >> y;
        a[i].first =x;
        a[i].second = y;
    }
    sort(a.begin(), a.end(), [](pair<ll,ll> a , pair<ll,ll> b){
        return a.second < b.second;
    });
    multiset<ll> p;
    for (int i = 0; i <k ; i++) p.insert(0);
    ll count = 0;
    for (int i = 0; i < n ;i++){
        ll currS = a[i].first;
        ll currE = a[i].second;
        auto it =  p.upper_bound(currS);
        if (it != p.begin()){
            --it;
            count++;
            p.erase(it);
            p.insert(currE);
        }
    }
    cout << count << endl;
    return 0;
}