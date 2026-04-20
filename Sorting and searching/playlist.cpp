// its a cses problem 

#include <bits/stdc++.h>

using namespace std;

int main(){

    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n ;i++) cin >> a[i];
    map<long long , int > mp;
    int l = 0; 
    int len = 0;
    for (int r = 0 ; r <n ;r++){
        mp[a[r]]++;
        while (mp[a[r]] > 1){
            mp[a[l]]--;
            l++;
        }
        len  = max(len, r-l + 1);
    }
    cout << len << endl;

}