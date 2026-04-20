#include <bits/stdc++.h>

using namespace std;

void solve(){
    int n;
    cin >> n;
    string s;
    cin >> s;

    int curr = count(s.begin(), s.end(), 'a') - count(s.begin(), s.end(), 'b');
    int pr = 0;
    map <int,int> lst;
    lst[pr] = -1;

    int ans = n;
    for (int i = 0; i <n ;i++){
        pr += s[i] == 'a' ? 1 : -1;
        lst[pr] = i;
        if (lst.count(pr-curr)){
            ans = min(ans, i-lst[pr-curr]);
        }

      
    }
    cout << (ans == n ? -1 : ans) << "\n";
}
int main(){

    int t;
    cin >> t;
    while (t--){
        solve ();
    }
}