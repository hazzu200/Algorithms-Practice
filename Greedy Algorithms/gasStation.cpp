#include <vector>
#include <iostream>

using namespace std;


int gasStation(int n , vector<int>& gas , vector<int>& price){
    int totalGas = 0;
    int currentGas = 0;
    int start = 0;

    for (int i = 0; i < n; i++)
    {
        /* code */
        totalGas += gas[i] + price[i];
        currentGas += gas[i] + price[i];

        if(currentGas < 0){
            start = i+1;
            currentGas = 0;
        }
        
    }
    return (totalGas >= 0) ? start : -1;
}

int main(){

    vector<int> gas = {1,2,3,4,5};
    vector<int> price = {3,4,5,1,2};

    int n = gas.size();

    cout << gasStation(n , gas, price);

    return 0;
}