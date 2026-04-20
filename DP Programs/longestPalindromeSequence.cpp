#include <iostream>
#include <vector>
#include <algorithm>


using namespace std;

void findPallindrome (vector<vector<int>>& dp , int& n , const vector<char>& characters){
    for (int length = 1; length <= n ; length++ ){
        for (int i = 0 ; i <= n-length ; i++){
            int j = i + length-1;
            if (i == j){
                dp[i][i] = 1;
            }else if (characters[i] == characters[j]){
                if (length == 2){
                    dp[i][j] = 2;
                }else{
                    dp[i][j] = dp[i+1][j-1] +2;
                }
            }else{
                dp[i][j] = max(dp[i+1][j], dp[i][j-1]);
            }
        }
    }
    cout << dp[0][n-1] <<endl;

    string leftPart = "";
    string rightPart = "";
    int i = 0 ; 
    int j = n-1;

    while (i <= j ){
        if (characters[i] == characters[j]){
            leftPart+= characters[i];
            if(i != j) rightPart+=characters[j];
            i++;
            j--;

        }else{
            if(dp[i+1][j] > dp[i][j-1]){
                i++;
            }else{
                j--;
            }
        }
    }
    reverse(rightPart.begin(), rightPart.end());
    cout << leftPart+rightPart << endl;

}

int main(){
    int n = 5;
    vector<char> characters  = { 'a' , 'b' ,'b' ,'b' , 'a'};

    vector<vector<int>> dp (n, vector<int> (n, 0));

    findPallindrome(dp, n , characters);

    return 0 ;
}