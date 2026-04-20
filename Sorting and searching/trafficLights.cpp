
// its a cses 

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, n;
    cin >> x >> n;

    set<int> lights;
    multiset<int> intervals;

    // Initially, two "virtual" lights at 0 and x
    lights.insert(0);
    lights.insert(x);

    // Only one interval: full street
    intervals.insert(x);

    for (int i = 0; i <n ; i++){
        int a ;
        cin >> a;
        auto right = lights.lower_bound(a);
        auto left = prev(right);
        int r = *right;
        int l = *left;
        intervals.erase(intervals.find(r-l));
        intervals.insert(a-l);
        intervals.insert(r-a);
        lights.insert(a);
        cout << *intervals.rbegin() << endl;

    }   
    return 0;
}