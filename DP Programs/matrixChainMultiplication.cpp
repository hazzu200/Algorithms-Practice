#include <iostream>
#include <vector>
#include <climits>
using namespace std;

vector<int> p = {30, 35, 15, 5, 10, 20, 25};
int n = p.size() - 1;
vector<vector<int>> m(n, vector<int>(n, 0));
vector<vector<int>> s(n, vector<int>(n, 0));

void matrixChainOrder() {
    for (int i = 0; i < n; i++) {
        m[i][i] = 0;
    }

    for (int l = 2; l <= n; l++) {
        for (int i = 0; i <= n - l; i++) {
            int j = i + l - 1;
            m[i][j] = INT_MAX;
            for (int k = i; k < j; k++) {
                int q = m[i][k] + m[k+1][j] + p[i] * p[k+1] * p[j+1];
                if (q < m[i][j]) {
                    m[i][j] = q;
                    s[i][j] = k;
                }
            }
        }
    }

    // Print result
    cout << "Minimum multiplication cost: " << m[0][n - 1] << endl;

    // Print optimal parenthesis using a lambda (inline recursive)
    auto print = [&](auto&& self, int i, int j) -> void {
        if (i == j) {
            cout << "A" << i + 1;
        } else {
            cout << "(";
            self(self, i, s[i][j]);
            self(self, s[i][j] + 1, j);
            cout << ")";
        }
    };

    cout << "Optimal parenthesization: ";
    print(print, 0, n - 1);
    cout << endl;
}

int main() {
    matrixChainOrder();
    return 0;
}
