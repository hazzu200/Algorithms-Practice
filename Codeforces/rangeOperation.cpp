#include <bits/stdc++.h>
using ll = long long;
using namespace std;
int main(){
   int t;
   cin >> t;
   while(t--){
    int n;
    cin >> n;
    ll bst = 0,mn = 0 , s= 0;
    for (int i  = 0; i < n ;i++){
        int x;
        cin >> x;
        s+=x;
        ll curr = (ll)(i+1)*(ll)(i+2)-s;
        mn = min(mn, curr);
        bst = max(bst, curr - mn);
    }
    cout << s+bst << "\n";
   }
   return 0;
}