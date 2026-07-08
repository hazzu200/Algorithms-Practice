#include <bits/stdc++.h>
using namespace std;
template <typename T> struct Fenwick {
  int n;
  vector<T> bit;

  Fenwick(int n) : n(n), bit(n + 1, 0) {}

  void add(int idx, T val) {
    for (; idx <= n; idx += idx & -idx)
      bit[idx] += val;
  }

  T sum(int idx) {
    T res = 0;
    for (; idx > 0; idx -= idx & -idx)
      res += bit[idx];
    return res;
  }

  T query(int l, int r) { return sum(r) - sum(l - 1); }
};

const int MAXA = 1000000;

int D[MAXA+1];
long long a[300005];

void precompute(){
  for (int i = 1; i <= MAXA; i++){
    for (int j = i ; j <= MAXA; j+=i){
      D[j]++;
    }
  }
}

int main(){
  precompute();

  int n, m ;
  cin >> n >> m;

  Fenwick<long long> ft(n);

  set<int> activeGuys;

  for (int i  =1; i <= n ;i++){
    cin >> a[i];
    ft.add(i,a[i]);
    if (a[i] > 2){
      activeGuys.insert(i);
    }
  }

  while (m--){
    int type, l , r;
    cin >> type >> l >>r;
    if (type == 1){
      auto it = activeGuys.lower_bound(l);

      while (it != activeGuys.end() && *it <= r){
        int idx = *it;

        long long delta = D[a[idx]] - a[idx];
        ft.add(idx, delta);

        a[idx] = D[a[idx]];
        if (a[idx] <=2){
          it = activeGuys.erase(it);
        }else{
          it++;
        }


      }
    }
        else{
        cout << ft.query(l,r) << "\n";
      }

  }

}
