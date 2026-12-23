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

int N, K;
ll ans;
vector<vector<int>> adj;
vector<int> sz, dp;

void dfs1(int n, int p)
{
    sz[n] = 1;

    for (auto c: adj[n])
    {
        if (c == p) continue;
        dfs1(c, n);
        sz[n] += sz[c];
    }

    if (sz[n] >= K) dp[1]++;
}

void dfs2(int n, int p)
{
    for (auto c: adj[n])
    {
        if (c == p) continue;
        dp[c] = dp[n];
        int orin = sz[n], oric = sz[c];
        sz[n] -= sz[c];
        if (orin >= K && sz[n] < K) dp[c]--;
        sz[c] += sz[n];
        if (oric < K && sz[c] >= K) dp[c]++;
        ans += dp[c];
        dfs2(c, n);
        sz[c] -= sz[n];
        sz[n] += sz[c];
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int t = 0; t < T; t++)
    {
        cin >> N >> K;
        adj = {};
        sz = {};
        dp = {};
        ans = 0;
        adj.resize(N + 1);
        sz.resize(N + 1);
        dp.resize(N + 1);

        for (int i = 0; i < N - 1; i++)
        {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        dfs1(1, -1);
        ans += dp[1];
        dfs2(1, -1);

        cout << ans << "\n";
    }
}
