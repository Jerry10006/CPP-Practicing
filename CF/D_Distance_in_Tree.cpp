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
ll ans = 0;
vector<vector<int>> adj, dp;

void dfs(int n, int p)
{
    dp[n][0] = 1;

    for (auto c: adj[n])
    {
        if (c == p) continue;
        dfs(c, n);

        for (int i = 0; i < K; i++)
        {
            ans += 1LL * dp[n][i] * dp[c][K - i - 1];
        }
        for (int i = 0; i < K; i++)
        {
            dp[n][i + 1] += dp[c][i];
        }
    }
    return;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> K;
    adj.resize(N + 1);
    dp.resize(N + 1, vector<int>(K + 1, 0));
    for (int i = 0; i < N - 1; i++)
    {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, -1);
    cout << ans;
    return 0;
}
