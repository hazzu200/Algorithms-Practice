#include <bits/stdc++.h>

using namespace std;
long long MOD = 1e18;
long long smallestD(long long x){
    for (long long i = 3 ; i <= MOD ; i++){
       int c = gcd(i, x);
       if (c == 1) return i; 
    }
    return x;
}

int main(){
    int t;
    cin >> t;

    while (t--){
        int n;
        cin >> n;

        long long a = LLONG_MAX;
        for (int i = 0; i < n ;i++){
            long long x;
            cin >> x ;
            a = min(a, x);
        }
        if (a % 2 !=0){
            cout << 2 << "\n";
        }else {
            long long b = smallestD(a);
            cout << b << "\n";
        }  
    }
    

}