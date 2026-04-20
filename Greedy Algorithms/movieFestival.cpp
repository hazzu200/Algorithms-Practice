#include <vector>
#include <iostream>
#include <algorithm>
 
using namespace std; 

int noOfMovies(int& n , vector<vector<int>>& movies){
    int currFinish = movies[0][1];
    int number = 1;
    for (int i = 1; i < n; i++)
    {
        /* code */
        if (currFinish <= movies[i][0] )
        {
            /* code */
            number++;
            currFinish = movies[i][1];
        }
        
    }
    return number;
    
}

int main(){
    int n ;
    cin >> n;

    vector<vector<int>> movies(n , vector<int> (2, 0));
    for (int i = 0; i < n; i++)
    {
        /* code */
        cin >> movies[i][0] >> movies[i][1] ;

    }
    sort(movies.begin(), movies.end(), [](vector<int>& a, vector<int>& b ){
        return a[1] < b[1];
    });
    cout << noOfMovies(n , movies);
    
    return 0;
}