#include <bits/stdc++.h>

using namespace std;

int sgn(int x){
    if (x > 0) return 1;
    else return -1;
}

int main(){
    int t;
    cin >> t;
    while (t--){
        int n;
        cin >> n ;
        vector<int> a(n);
        for (int i = 0; i < n ;i++) cin >> a[i];
        long long ans = 0;
        for (int i = 0; i < n ;i++){
            int curr = a[i];
            int j = i; 
            while (j < n && sgn(a[i]) == sgn(a[j])){
                curr = max(curr, a[j]);
                j++;
            }
            ans += curr;
            i = j-1;

        }
        cout << ans << "\n";
    }
}