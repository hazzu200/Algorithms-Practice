#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int LCS(int n, int m, vector<int> a, vector<int> b, vector<vector<int>> &dp)
{
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            if (a[i - 1] == b[j - 1])
            {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else
            {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    return dp[n][m];
}
void printLCS (int n , int m , vector<int> a, vector<int> b, vector<vector<int>> dp){
    vector<int> result ;
    int i = n;
    int j = m;

    while ( i > 0 && j > 0){
        if (a[i-1] == b[j-1])
        {
            /* code */
            result.push_back(a[i-1]);
            i--;
            j--;
        }else{
            (dp[i][j-1] > dp[i-1][j]) ? j-- : i--;
        }
        
    }
    reverse(result.begin(), result.end());
   for (int val :result){
        cout << val  << " ";
   }
   cout << endl;
    
    
    
}

int main()
{

    int n;
    int m;
    cin >> n >> m;

    vector<int> a(n, 0);
    vector<int> b(m, 0);
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int p = 0; p < n; p++)
    {
        cin >> a[p];
    }
    for (int x = 0; x < m; x++)
    {
        /* code */
        cin >> b[x];
    }

    cout << LCS(n, m, a, b, dp) << endl;
    printLCS(n, m , a , b ,dp);
    return 0;
}