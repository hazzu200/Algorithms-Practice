#include <bits/stdc++.h>

using namespace std;

int main(){

    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        string s1;
        string s2;

        cin >> s1;
        cin >> s2;

        multiset<char> s;
        for (int i = 0; i < n ;i++){
            s.insert(s2[i]);
        }
        bool found = true;
        for (int i = 0 ; i < n ;i++){
            auto it  = s.find(s1[i]);
            if (it == s.end()){
                found = false;
                break;
            }else{
                s.erase(it);
            }
        }
        if (found) cout << "YES" << "\n";
        else cout << "NO" << "\n";

    }
}