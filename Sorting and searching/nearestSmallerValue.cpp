// its a cses problem

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
int main(){
    int n;
    cin >> n;
    vector<ll> a(n);
    for (int i = 0; i < n ;i++) cin >> a[i];

    stack<pair<ll,int>> s;
    vector<int> result(n);

    for (int i = 0; i < n ;i++){

        while (!s.empty() && s.top().first >= a[i]){
            s.pop();
        }

        if (s.empty()){
            result[i]  = 0;
        }else{
            result[i] = s.top().second+1;  
        }
        s.push({a[i], i});
    }

    for (int i = 0 ; i< n ;i++){
        cout << result[i] << " ";
    }
    cout << endl;
    return 0;
}