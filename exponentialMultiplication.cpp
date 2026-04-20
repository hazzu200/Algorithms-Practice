// if we wanna for example comput a^b % d then for higher values of b it would create a monstrosity of complexity 
#include <iostream>
using namespace std;

int main(){
    long long a = 13; // exponenet
    long long b  = 2 ; // base
    long long mod = 100;
    long long res = 1; //has our answer
    while(b){
        if(b%2 == 1) res = (res*a) % mod;
        a = (a*a) % mod;
        b /= 2;
    }
}