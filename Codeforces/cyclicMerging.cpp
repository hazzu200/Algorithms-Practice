#include <bits/stdc++.h>
using namespace std;

int main(){
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vector<int> a(n+1);
        for (int i = 0; i < n ;i++) cin >> a[i];
        int m = 0;
        for (int i = 0; i < n ;i++){
            if (a[i] > a[m]){
                m = i;
            }
        }
        a[n] = a[0];
       long long k = -a[m];
        for (int i = 0; i < n ;i++) k+= max((long long)a[i], (long long)a[i+1]);
        cout << k << "\n";
    }
}