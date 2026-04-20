// its a cses problem 

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
int main(){

    int n;
    cin >> n;
    vector<ll> arr(n);
    for (int i = 0; i < n ;i++) cin >> arr[i];
    ll count = 0;
    int l = 0;
    unordered_map<ll ,int> seen;
    for (int r = 0; r <  n ; r++){
        seen[arr[r]]++;
        while (seen[arr[r]] > 1){
            seen[arr[l]]--;
            l++;
        }
        count += (r-l) + 1;
    }
    cout << count << endl;
    return 0;
}