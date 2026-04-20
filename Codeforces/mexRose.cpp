#include <bits/stdc++.h>

using namespace std;

int main(){

    int t;
    cin >> t;
    while (t--){
        int n,k;

        cin >> n >> k;
        map<int,int> freq;
        int k_count = 0;
        for (int i = 0 ; i < n ; i++){
            int x;
            cin >> x ;
            if (x == k){
                k_count++;
            }
            freq[x]++;
        }
        int missing = 0;
        for (int i = 0 ; i < k; i++){
            if (freq[i] == 0) missing++;
        }
        cout << max(missing, k_count)<< "\n";

    }
}