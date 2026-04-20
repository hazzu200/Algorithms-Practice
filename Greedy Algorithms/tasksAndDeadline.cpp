#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool compare(vector<int>& a, vector<int>& b){
    return a[0] < b[0];
}

long long tasksAndDeadline(int& n , vector<vector<int>>& tasks ){
    long long totalTime = 0;
    long long totalScore = 0;

    for (int i = 0; i < n; i++)
    {
        /* code */
       totalTime += tasks[i][0];


       totalScore += tasks[i][1] - totalTime;
    }
    
    return totalScore;
}

int main(){
    int n ;
    cin >> n;
    vector<vector<int>> tasks(n, vector<int> (2));

    for (int i = 0; i < n; i++)
    {
        /* code */
        cin >> tasks[i][0] >> tasks[i][1];
    }

    sort(tasks.begin(), tasks.end(), compare);
    cout << tasksAndDeadline(n , tasks) << endl;;
    
    return 0;
}