#include <iostream>
#include <vector>

using namespace std;

string toBinary(int& num , int& base){
    string bin = "";
    for (int i = base-1; i >= 0; i--){
        int bit = (num >> i) & 1;
        bin += (bit ? 1 : 0);

    }
}
int main(){
    int num = 4;
    int base = 2;
    cout << toBinary <<endl;
    return 0;
}