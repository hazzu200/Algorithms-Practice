#include <iostream>
#include <vector>

using namespace std;

int minPlatforms(vector<int>& arr, vector<int>& dep, int n ){
    int platforms = 0;
    int depTime = 0;
    int arrTime = 0;
    int maxPlatforms = 0;

    while (depTime < n && arrTime < n ){
        if (arr[arrTime] <= dep[depTime])
        {
            /* code */
            platforms++ ;
            arrTime++;
        }else{
            depTime++;
            platforms--;
        }
        maxPlatforms = max(platforms, maxPlatforms);
    }

    return platforms;

}

int main(){
    vector<int> arr = {900, 940, 950, 1100, 1500, 1800};
    vector<int> dep = {910, 1200, 1120, 1130, 1900, 2000};
    int n = arr.size();

    sort(arr.begin(), arr.end());
    sort(dep.begin(), dep.end());

    cout << minPlatforms(arr, dep , n) << endl;
    
    return 0;   
}