// its a cses problem


#include <bits/stdc++.h>

using namespace std;
using ll  = long long;
int main(){

    int n , x; 
    cin >> n >> x;
    vector<ll> a(n);
    for (int i = 0; i < n ;i++) cin >> a[i];

    int r = 0;
    int l = 0;
    ll count =0;
    ll sum = 0;
    while (r < n ){
        sum+=a[r];
        while (sum > x && l <= r){
            sum-=a[l];
            l++;
        }
        if (sum  == x ) count++;
        r++;
    }
    cout << count << endl;


    return 0;
}