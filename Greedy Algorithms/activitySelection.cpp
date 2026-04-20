#include <iostream>
#include <vector>

using namespace std;

int activitySelection(int n , vector<int>& start , vector<int>& finish, vector<pair<int,int>>& activities){
    int count = 1;
    int lastFinish = activities[0].first;

    for (int i = 1; i < n; i++)
    {
        /* code */
        int currentStart = activities[i].second;
        int currentEnd = activities[i].first;

        if (currentStart > lastFinish)
        {
            /* code */
            count ++ ;
            lastFinish = currentEnd;

        }
        
    }
    
}



int main(){

    vector<int> start = {1, 3, 0, 5, 8, 5};
    vector<int> finish = {2, 4, 6, 7, 9, 9};

    int n = start.size();

    vector<pair<int,int>> activites ;
    for (int i = 0; i < n; i++)
    {
        /* code */
        activites.push_back({finish[i], start[i]});
    }

    sort(activites.begin(), activites.end());

    cout << activitySelection(n, start , finish, activites) << endl;

    


    return 0;
}