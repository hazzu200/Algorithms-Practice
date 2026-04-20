#include <iostream>
#include <vector>
#include <algorithm> 

using namespace std;

int noOfcubes(int&n , vector<int>& cubes){

    vector<int> tops;
    for (int i = 0; i < n; i++)
    {
        /* code */
        int cube = cubes[i];
        auto t = upper_bound(tops.begin(), tops.end(), cube);
        if (t == tops.end())
        {
            /* code */
            tops.push_back(cube);
        }else{
            *t = cube;
        }
    }
    return tops.size();
    
}

int main(){
    int n ;
    cin >> n;

    vector<int> cubes  (n);
    for(int i = 0; i < n ; i++){
        cin >> cubes[i];
    }
    cout << noOfcubes(n , cubes) << endl;
    return 0;
}