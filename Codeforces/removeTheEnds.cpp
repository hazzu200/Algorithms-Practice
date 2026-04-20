#include <bits/stdc++.h>
using namespace std;

void solve(){
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n ;i++) cin >> a[i];
    int i = 0; 
    int j = n-1;
    long long cost = 0;
    while (i <= j){
        if ((a[i] > 0 && a[j] > 0) || (a[i] < 0 && a[j] < 0)){
            cost = max(abs(a[i]), abs(a[j]));
            if (abs(a[i]) > abs(a[j])) i++;
            else j--;
        }else if (a[i] > 0 && a[j] < 0){
            cost = max(abs(a[i]), abs(a[j]));
            if (abs(a[i]) > abs(a[j])) i++;
            else j--;
        }else{
            i++;
        }
        
    }
    cout << cost << "\n";
}

int main(){
    int t;
    cin >> t;
    while (t--){
        solve();
    }
}