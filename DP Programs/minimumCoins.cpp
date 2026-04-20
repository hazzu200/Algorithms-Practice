    #include <iostream>
    #include <vector>
    #include <climits>

    using namespace std;

    int minimumCoins(int sum, int n , vector<int> coins , vector<int> dp){
        for (int i = 1; i <= sum; i++)
        {
            /* code */
            for (int j = 0; j < n ;j++)
            {
                /* code */
                if (i-coins[j] >= 0 && dp[i-coins[j]] != INT_MAX)
                {
                    /* code */
                    dp[i] = min(dp[i], dp[i-coins[j]] + 1);
                }
                
                
            }
            
        }
        if (dp[sum] != INT_MAX)
        {
            return dp[sum];
        }else{
            return -1;
        }
        
        
    }


    int main(){
        int n;
        int sum;

        cin >> n >> sum;

        vector<int> coins (n);

        for (int k = 0; k < n ; k++)
        {
            /* code */
            cin>> coins[k];
        }
        vector<int> dp (sum+1, INT_MAX);
        dp[0] = 0;
    cout <<  minimumCoins(sum, n, coins, dp) << endl;

    }