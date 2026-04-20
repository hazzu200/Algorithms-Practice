// tournamenet problem zco 2013

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> s(n);
    
    for (int i = 0; i < n; i++) {
        cin >> s[i];
    }

    sort(s.begin(), s.end());

    // Build prefix sums
    vector<long long> prefix(n);
        prefix[0] = s[0];
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + s[i];
        }

        long long revenue = 0;
        for (int i = 0; i < n; i++) {
            long long sum_after = prefix[n - 1] - prefix[i]; // sum of teams after i
            long long count_after = n - i - 1;               // number of teams after i
            revenue += sum_after - count_after * s[i];
        }

        cout << revenue << endl;
        return 0;
}