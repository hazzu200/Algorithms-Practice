#include <iostream>
#include <vector>
#include <climits>

using namespace std;


int removingDigits(int n , vector<int>& dp){

    for (int i = 1; i <= n ; i++)
    {
        /* code */
        int temp  = i;
        while (temp > 0 ){
            int digit  = temp % 10;
            temp /= 10;
            if (digit != 0 && i-digit >= 0 )
            {
                /* code */
                dp[i] = min(dp[i],  dp[i-digit] + 1);
            }
            
        }
    }
    return dp[n];
}


int main(){
    int n;
    cin >> n;



    vector <int> dp (n+1, INT_MAX);
    dp[0] = 0;
    cout << removingDigits(n , dp) << endl;

}