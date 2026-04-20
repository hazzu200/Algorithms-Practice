// A faster way of finding a primes upto N 
#include <iostream>
#include <vector>

using namespace std;

int main(){
    int n = 50;
    vector<bool> isPrime(n+1, true); // all the prime numbers that r till 51 and mark them all as primes for now
    isPrime[0] = isPrime[1] = false; // mark 0 and 1 as not primes they are actually not priems;
    for (int i = 2; i*i <= n ; i++){
        if(isPrime[i]){
            for (int j = i*i ; j <= n; j+= i){ // all the multiples of i are not prime numbers
                isPrime[j]  = false;
            }
        }
    }
    for (int i = 2; i <= n; i++){
        if (isPrime[i]) cout << i << " "  << endl; // if the prime number is there its a prime factor 
    }
}

