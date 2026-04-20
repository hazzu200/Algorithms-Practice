#include <bits/stdc++.h>
using namespace std;

void recur(const vector<vector<int>>& a, const vector<vector<int>>& b, vector<vector<int>>& x, int i, int j, int rows, int columns) {
    // Base Case: All rows processed
    if (i >= rows) return;

    // Work: Add current elements
    x[i][j] = a[i][j] + b[i][j];

    // Recursive Step
    if (j + 1 < columns) {
        // Next column
        recur(a, b, x, i, j + 1, rows, columns);
    } else {
        // End of row reached, move to next row, first column
        recur(a, b, x, i + 1, 0, rows, columns);
    }
}

int main() {
    int r, c;
    if (!(cin >> r >> c)) return 0;

    // Fixed the vector syntax here: added the missing '>'
    vector<vector<int>> a(r, vector<int>(c, 0));
    vector<vector<int>> b(r, vector<int>(c, 0));
    vector<vector<int>> x(r, vector<int>(c, 0));

    // Input for Matrix A
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cin >> a[i][j];
        }
    }
    // Input for Matrix B
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cin >> b[i][j];
        }
    }

    recur(a, b, x, 0, 0, r, c);

    // Output for Matrix X
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (j > 0) cout << " ";
            cout << x[i][j];
        }
        cout << "\n";
    }

    return 0;
}