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
int N, M;
vector<vector<int>> adj;
vector<ll> dp, up;

void dfs1(int n, int p)
{
    dp[n] = 1;

    for (auto c: adj[n])
    {
        if (c == p) continue;
        dfs1(c, n);
        dp[n] = (dp[n] * (dp[c] + 1)) % M;
    }
}

void dfs2(int n, int p)
{
    int k = adj[n].size();
    vector<ll> pre(k + 1, 1), suf(k + 1, 1);

    for (int i = 0; i < k; i++)
    {
        int v = adj[n][i];
        if (v != p) pre[i + 1] = (pre[i] * (dp[v] + 1)) % M;
        else pre[i + 1] = (pre[i] * (up[n] + 1)) % M;
    }

    for (int i = k - 1; i >= 0; i--)
    {
        int v = adj[n][i];
        if (v != p) suf[i] = (suf[i + 1] * (dp[v] + 1)) % M;
        else suf[i] = (suf[i + 1] * (up[n] + 1)) % M;
    }

    for (int i = 0; i < k; i++)
    {
        int v = adj[n][i];
        if (v == p) continue;

        up[v] = pre[i] * suf[i + 1] % M;
        dfs2(v, n);
    }
}


int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;
    adj.resize(N + 1);
    dp.resize(N + 1);
    up.resize(N + 1);
    up[1] = 0;


    for (int i = 0; i < N - 1; i++)
    {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs1(1, -1);
    dfs2(1, -1);

    for (int i = 1; i <= N; i++)
    {
        cout << dp[i] * (up[i] + 1) % M << "\n";
    }
    return 0;
}
