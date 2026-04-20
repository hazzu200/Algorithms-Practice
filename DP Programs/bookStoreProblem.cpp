#include <iostream>
#include <vector>
using namespace std;

int solution(int maximumPrice, int n, vector<int>& priceOfBooks, vector<int>& numberOfPages) {
    vector<int> dp(maximumPrice + 1, 0); // dp[j] = max pages with budget j

    for (int i = 0; i < n; i++) {
        for (int j = maximumPrice; j >= priceOfBooks[i]; j--) {
            dp[j] = max(dp[j], dp[j - priceOfBooks[i]] + numberOfPages[i]);
        }
    }

    return dp[maximumPrice];
}

int main() {
    int n, maximumPrice;
    cin >> n >> maximumPrice;

    vector<int> priceOfBooks(n);
    vector<int> numberOfPages(n);

    for (int i = 0; i < n; i++) {
        cin >> priceOfBooks[i];
    }

    for (int i = 0; i < n; i++) {
        cin >> numberOfPages[i];
    }

    cout << solution(maximumPrice, n, priceOfBooks, numberOfPages) << endl;
    return 0;
}
