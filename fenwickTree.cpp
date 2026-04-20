#include <iostream>
#include <vector>


using namespace std;

void update(vector<int>& fenwickTree , int idx, int delta ){
    while (idx < fenwickTree.size()){
        fenwickTree[idx] += delta;
        idx += idx & - idx;
    }
}

int preFixSumUptoI(vector<int>& fenwickTree, int idx){
    int res = 0;
    while (idx > 0){
        res+= fenwickTree[idx];
        idx-= idx& - idx;
    }

    return res;
}


int main(){
    int n = 10;
    vector<int> fenwickTree(n+1, 0);
    vector<int> arr = {0, 1, 7, 3, 0, 7, 8, 3, 2, 6, 2};
    for (int i =  1;  i < n ; i++){
        update(fenwickTree , i , arr[i]);
    }
    int sum = preFixSumUptoI(fenwickTree, 5);
    cout << sum << endl;
    return 0;
}