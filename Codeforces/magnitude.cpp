#include <bits/stdc++.h>
using namespace std;
#define ll long long 

int main(){
    int t;
    cin >> t;
    while (t--){
        int n;
        cin >> n;
        ll sum  = 0;
        ll mn = 0;
        for (int i = 0; i < n ;i++){
            int x;  
            cin >> x;
            sum += x;
            mn = min(mn, sum);
        }
        cout << sum - 2*mn << "\n";

    }
    return 0;
}