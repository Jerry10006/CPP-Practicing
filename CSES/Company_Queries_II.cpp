#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <map>
#include <unordered_map>
#include <chrono>
#include <cmath>
using namespace std;
using ll = long long;

#define pii pair<int, int>
vector<vector<int>> adj, up;
vector<int> depth;
const int LOG = 20;

void dfs(int n, int d, int p)
{
    depth[n] = d;
    if (p != -1) up[n][0] = p;
    for (auto c: adj[n])
    {
        dfs(c, d + 1, n);
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    adj.resize(N + 1);
    depth.resize(N + 1);
    up.resize(N + 1, vector<int>(LOG));
    for (int i = 2; i <= N; i++)
    {
        int tmp;
        cin >> tmp;
        adj[tmp].push_back(i);
    }

    for (int i = 0; i < LOG; i++) up[1][i] = 1;
    dfs(1, 1, -1);
    for (int i = 1; i < LOG; i++)
    {
        for (int j = 1; j <= N; j++)
        {
            up[j][i] = up[up[j][i - 1]][i - 1];
        }
    }

    for (int i = 0; i < Q; i++)
    {
        int a, b;
        cin >> a >> b;
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];

        for (int j = 0; j < LOG; j++)
        {
            if (diff & 1 << j) a = up[a][j];
        }

        if (a == b)
        {
            cout << a << "\n";
            continue;
        }

        for (int j = LOG - 1; j >= 0; j--)
        {
            if (up[a][j] != up[b][j])
            {
                a = up[a][j], b = up[b][j];
            }
        }

        cout << up[a][0] << "\n"; //important 要記得!! 不是a 是up[a][0]
    }
    return 0;
}
