#include <bits/stdc++.h>
using namespace std;


void solve(){
    string s;
    cin >> s;
    int twos = 0;
    int threes = 0;
    long long originalSum = 0;
    for (char c : s){
        int digit = c -'0';
        originalSum+=digit;
        if (digit == 2){
            twos++;
        }else if (digit == 3){
            threes++;
        }
    }
    for (int i = 0; i <= twos; i++){
        for(int j = 0; j<=threes; j++){
            if ((originalSum + (long long)i * 2 + (long long)j * 6) % 9 == 0){
                cout << "YES" << "\n";
                return;
            }
        }
    }
    cout << "NO" << "\n";
    return;
    
}

int main(){
    int t;
    cin >> t;
    while (t--){
        solve();
    }
}