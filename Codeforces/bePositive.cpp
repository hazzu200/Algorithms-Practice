#include <bits/stdc++.h>

using namespace std;

int main(){
    int t;
    cin >> t;
    while (t--)
    {
        /* code */

        int n;
        cin >> n;
        int negCount = 0;
        int zeroCount = 0;
        int ans = 0;
        for (int i = 0 ; i < n ;i++){
            int x;
            cin >> x;
            if (x == -1) negCount++;
            if (x == 0) zeroCount++;
        }
        if (negCount % 2 != 0){
            ans += 2;
        }
        ans+=zeroCount;

        cout << ans << "\n";
    }
    
    return 0;
}