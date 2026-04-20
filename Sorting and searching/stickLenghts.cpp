#include <bits/stdc++.h>

using namespace std;

int main(){
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0 ; i < n ; i++) cin >> a[i];

    sort(a.begin(), a.end());
    long long median = 0;
    if (n % 2 == 0){
        int x = (n+1)/2;
        median = a[x-1];
    }else{
        int x = n/2;
        median = a[x];
    }
    
    long long ans = 0;
    for (int i = 0; i  < n ; i++){
        long long curr = abs(median-a[i]);
        ans+=curr;
    }
    cout << ans << endl;

    return 0;
}