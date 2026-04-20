// its a cses problem 

#include <bits/stdc++.h>

using namespace std;

bool check(vector<long long>& a , int n , int k, long long maxSum){
    int subArrays = 1;
    long long currSum = 0 ;
    for (int i = 0 ; i < n ;i++){
        if (currSum + a[i] > maxSum){
            subArrays++;
            currSum = a[i];
        }else{
            currSum+=a[i];
        }
    }
    return subArrays<=k;
}

int main(){

    int n, k;
    cin >> n >> k;
    vector<long long> a(n);

    for (int i = 0; i < n ; i++) cin >> a[i];
    long long low = 0;
    long long high  = 0;

    for (long long val: a){
        low = max(low, val);
        high+=val;
    }

    long long ans = high;

    while (low <= high){
        long long mid = (low+high)/2;
        if (check(a, n , k, mid)){
            ans = mid;
            high = mid-1;
        }else{
            low  = mid+1;
        }
    }


    cout << ans << endl;

    return 0;
}