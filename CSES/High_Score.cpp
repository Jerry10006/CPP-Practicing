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

#define pii pair<ll, ll>

ll INF = 1e18;

vector<bool> canReachN;
vector<vector<int>> ADJ;
void dfs(int n)
{
    canReachN[n] = true;
    for (auto u: ADJ[n])
    {
        if (canReachN[u]) continue;
        dfs(u);
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    ll N, M;
    cin >> N >> M;
    vector<pair<ll, pii>> adj;
    vector<ll> dist(N + 1, -INF);
    ADJ.resize(N + 1);
    canReachN.resize(N + 1, false);
    for (int i = 0; i < M; i++)
    {
        ll a, b, x;
        cin >> a >> b >> x;
        adj.push_back({a, {x, b}});
        ADJ[b].push_back(a);
    }
    dist[1] = 0;
    dfs(N);
    for (int i = 0; i < N - 1; i++)
    {
        for (auto [s, e]: adj)
        {
            auto [d, end] = e;
            if (dist[s] != -INF && dist[s] + d > dist[end])
            {
                dist[end] = dist[s] + d;
            }
        }
    }

    for (auto [s, e]: adj)
    {
        auto [d, end] = e;
        if (dist[s] != -INF && dist[s] + d > dist[end])
        {
            dist[end] = dist[s] + d;
            if (canReachN[end])
            {
                cout << -1;
                return 0;
            }
        }
    }

    cout << dist[N];
    return 0;
}
