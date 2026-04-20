#include <bits/stdc++.h>

using namespace std;

int main(){
    int t;
    cin >> t;

    while (t--){
        int n;
        cin >> n;
        
        vector<long long> odd;
        int oddCount = 0;
        long long evenSum = 0;
        for (int i = 0; i < n ;i++){
            long long x;
            cin >> x;
            if (x % 2 == 0) evenSum+=x;
            else{
                oddCount+=1;
                odd.push_back(x);
            }
        }
        sort(odd.begin(), odd.end());
     
        if (oddCount == 0){
            cout << 0 << "\n";
        }
        else if (oddCount == 1){
            cout << odd[0] + evenSum << "\n";
        }else{
            int i = 0;
            int j = oddCount-1;
            long long oddSum = 0;
            while (i <= j){
                oddSum += odd[j];
                j--;
                i++;    
            }
            cout << evenSum+oddSum << "\n"; 
        }
    }
}