#include <bits/stdc++.h>
using namespace std;
const int plank1 = 18;
const int plank2 = 21;
const int plank3 = 25; 

void solve(){
    int n;
    cin >> n;
    double x = (double)n/6;    
    int y= (int)ceil(x);
    cout << y+n << "\n";
}

int main(){
    solve();
    return 0;
}