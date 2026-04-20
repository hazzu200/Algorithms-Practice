// its a cses problem 

#include <bits/stdc++.h>

using namespace std;



int main(){
    int n,m;
    long long k;
    cin >> n >> m >> k;

    vector<long long> P(n);
    vector<long long> A(m);

    for (int i = 0 ; i < n ; i++) cin >> P[i];
    for (int i = 0 ; i < n ; i++) cin >> A[i];

    sort(P.begin(), P.end());
    multiset<long long> aSet(A.begin(), A.end());

    int count = 0; 
    for (int i= 0 ; i < n ; i++){
        auto it = aSet.lower_bound(P[i] - k);
        if (it != aSet.end() && *it <= P[i] + k){
            count++;
            aSet.erase(it);
        }
    }
    cout << count <<endl;
    
    
}