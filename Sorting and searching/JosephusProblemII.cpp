//its a cses problem

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long k; // k can be up to 10^9
    cin >> n >> k;

    set<int> s;
    for (int i = 1; i <= n; i++) s.insert(i);
    auto it  = s.begin();
    while (!s.empty()) {
        if (s.size()==1){
            cout << *it << endl;
            break;
        }
        long long steps = k%s.size();
        for (long long i = 0 ; i < steps ; i++){
            it++;
            if (it == s.end()) it = s.begin();
        }
        cout << *it << " ";
        auto toErase = it;
        it++;
        if (it == s.end()) it = s.begin();
        s.erase(toErase);
    }
    cout << endl;
    return 0;
}