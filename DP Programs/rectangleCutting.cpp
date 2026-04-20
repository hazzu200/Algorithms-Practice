#include <iostream>
#include <vector>

using namespace std;
int rectangleCuts( int a , int b, vector<vector<int>>& dp){

    for (int i = a; i > 0 ; i--)
    {
        /* code */
        for (int j = 0; j > 0; j -- )
        {
            /* code */
            if (i == j)
            {
                /* code */
                return 0;
            }else{
                dp[i][j] = 1 + min(dp[i+1][j] , dp[i][j+1]);
            }
            
        }
        
    }
    

    return 0;
}

int main(){
    int a ;
    int b; 
    cin >> a >> b;
    if (a == b)
    {
        /* code */
        cout << 0 << endl;
    }
    

    vector<vector<int>> dp (a+1, vector<int>  (b+1, 0));


    return 0;
}

// continute later too hard 