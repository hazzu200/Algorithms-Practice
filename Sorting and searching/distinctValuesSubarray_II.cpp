// its a cses problem 

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
int main(){

    int n, k;
    cin >> n >> k;
    vector<ll> arr(n);
    for (int i = 0; i < n ;i++) cin >> arr[i];
    ll count  = 0;
    int l = 0;
    map<ll,int> f;
    for (int r = 0; r < n ; r++){
        f[arr[r]]++;
        while ((int)f.size() > k){
            f[arr[l]]--;
            if (f[arr[l]] == 0) f.erase(arr[l]); 
            l++;
        }
        count += r-l+1;
    }
    cout << count << endl;
    return 0;
}