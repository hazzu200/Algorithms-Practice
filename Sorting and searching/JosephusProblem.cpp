//its a cses problem 
#include <bits/stdc++.h>

using namespace std;

int main(){


    int n, k;
    cin >> n >> k;
    set<int> s;
    for (int i = 1; i <= n ; i++){
        s.insert(i);
    }

    vector<int> removeOrder;
    int curr = 0;
    while(!s.empty()){
        auto it  = s.upper_bound(curr);
        if (it == s.end()) it = s.begin();
        for (int i = 0; i < k; i++) it++;
        if (it == s.end()) it = s.begin();
        removeOrder.push_back(*it);
        curr = *it;
        s.erase(it);
    }

    for (int val : removeOrder){
        cout << val << " ";
    }
    cout << endl;
    return 0;
}