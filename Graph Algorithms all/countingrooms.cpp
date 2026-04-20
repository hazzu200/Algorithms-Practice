#include <vector>
#include <iostream>

using namespace std;

int n;

int m;

vector<string> grid;
vector<vector<bool>> visited;

void search(int i, int j)
{
    if (i < 0 || j < 0 || i >= n || j >= m)
        return;
    if (visited[i][j])
        return;
    if (grid[i][j] == '#')
        return;

    visited[i][j] = true ;
    search(i - 1, j);

    search(i + 1, j);

    search(i, j - 1);

    search(i, j + 1);
}

int main()
{

    int rooms = 0;
    cin >> n >> m;
    grid.resize(n);
    visited.assign(n , vector<bool> (m, false));
    for (int i = 0; i < n; i++)
    {
        /* code */
        cin >> grid[i];
    }

    for (int i = 0; i < n; i++)
    {
        /* code */
        for (int j = 0; j < m; j++)
        {
            /* code */
            if (!visited[i][j] && grid[i][j] == '.')
            {
                /* code */
                search(i, j);
                rooms++;
            }
        }
    }
    cout << rooms << endl;

    return 0;
}