#include <bits/stdc++.h>

using namespace std;

int main(){
    int t;
    cin >> t;
    while (t--)
    {
        /* code */
            int n ;
         cin >> n;
         set<int> q;
         for (int i = 0; i < n ;i++){
            int x;
            cin >> x;
            q.insert(x);
         }
         cout << 2*(q.size()) -1 << "\n";
         
    }

    


}