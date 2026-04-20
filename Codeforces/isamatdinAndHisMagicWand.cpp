#include <bits/stdc++.h>
using namespace std;
int main(){

    int t;
    cin >> t;
    while (t--){
        int n;
        cin >> n;
        int oddCount = 0;
        int evenCount = 0;
        vector<int> a(n);
        for (int i = 0; i < n; i++){
            int x;
            cin >> x;
            a[i] = x;
            if (x % 2 !=0) oddCount++;
            else evenCount++;
        }

        if (evenCount == n || oddCount == n){
            for (int x : a){
                cout << x << " ";
            }
            cout << "\n";
        }else if (evenCount >= 1 || oddCount >= 1 ){
            sort(a.begin(), a.end());
            for (int x : a){
                cout << x << " ";
            }
            cout << "\n";
        }
    }
}