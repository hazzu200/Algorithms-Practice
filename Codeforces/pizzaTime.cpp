#include <iostream>

using namespace std;

// The solve function is updated to use long long for all slice counts (n, m1, total_hao_eats, next_n).
long long solve() {
    // n must be long long as it can be up to 10^9
    long long n;
    if (!(cin >> n)) return 0; 

    // total_hao_eats must be long long as it can approach 5 * 10^8
    long long total_hao_eats = 0;

    // Loop until there are 2 or fewer slices left
    while (n >= 3) {
        // Step 1: Calculate m1 (Hao's share) = floor(n/3)
        // m1 is automatically long long here
        long long m1 = n / 3; 
        
        // Step 2: Accumulate Hao's total slices
        total_hao_eats += m1;
        
        // Step 3: Calculate m3 (The remaining slices for the next day) = ceil(n/3)
        // Using (n + 2) / 3 is the correct integer method for ceil(n/3)
        long long next_n = (n + 2) / 3; 

        // Step 4: Update n for the next iteration
        n = next_n;
    }

    return total_hao_eats;
}

int main() {
    // Standard competitive programming practice for fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    // Read the number of test cases (t can be int as it's small)
    if (!(cin >> t)) return 0; 

    while (t--) {
        cout << solve() << "\n";
    }

    return 0;
}