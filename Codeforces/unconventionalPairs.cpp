#include <bits/stdc++.h>

using namespace std;

int main(){

    int t;
    cin >> t;
    while (t--){
        int n;
        cin >> n;
        
        vector<int> a(n);
        for (int i = 0 ; i < n ; i++){
            cin >> a[i];
        }
        sort(a.begin(), a.end());
        if (n == 2){
            int maxDifference = a[1] - a[0];
            cout << maxDifference << "\n";
        }else{
          int maxDifference = 0;
          for (int i = 0 ; i< n; i+=2){
            int currDiff = a[i+1] - a[i];
            maxDifference = max(maxDifference, currDiff);
        }

        cout << maxDifference <<"\n";
        }

    }
}