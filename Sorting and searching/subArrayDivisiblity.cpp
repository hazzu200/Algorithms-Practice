// its a cses problem 

#include <bits/stdc++.h>

using namespace std;

using ll = long long;

int main(){

    int n;
    cin >> n;
    vector<ll> a(n);
    for (int i = 0; i <n ; i++) cin >> a[i];

    map<ll, int> mod;
    mod[0] = 1;
    ll count = 0;
    ll currSum= 0; 
    for (int i = 0; i < n ; i++){
        currSum+=a[i];
        int remainder = ((currSum % n )+n)%n;
        if (mod.find(remainder) != mod.end() ){
            count+=mod[remainder];
        }
        mod[remainder]++;
    }
    cout << count << endl;
    return 0;
   
}