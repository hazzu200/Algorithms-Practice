// its a cses problem 

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> arr(n);
    for(int i = 0; i < n; i++) cin >> arr[i];

    // Step 1: store positions of each number
    vector<int> pos(n + 1);
    for(int i = 0; i < n; i++) {
        pos[arr[i]] = i;
    }

    // Step 2: count rounds
    int rounds = 1;  // first round always exists
    for(int i = 2; i <= n; i++) {
        if(pos[i] < pos[i - 1]) {
            // If current number is before the previous number in original array,
            // we need a new round
            rounds++;
        }
    }

    cout << rounds << endl;
    return 0;
}