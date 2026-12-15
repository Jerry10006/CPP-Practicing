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
ll N;
vector<ll> val, sz;
vector<vector<ll>> adj, tsz;

void dfs(ll n, ll p)
{
    sz[n] = 1;
    ll total = 0;
    for (auto c: adj[n])
    {
        if (c == p) continue;
        dfs(c, n);
        sz[n] += sz[c];
        total += sz[c];
        tsz[n].push_back(sz[c]);
    }

    tsz[n].push_back(N - (total + 1));
}

bool check(ll n)
{
    ll x = sqrt(n);
    return x * x == n;
}

ll cal(vector<ll>& ssz)
{
    ll x1 = 0, x2 = 0, x3 = 0;
    for (auto x: ssz)
    {
        x3 += x * x2;
        x2 += x * x1;
        x1 += x;
    }

    return x2 + x3;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    ll T;
    cin >> T;

    for (ll t = 0; t < T; t++)
    {
        cin >> N;
        val.resize(N + 1);
        sz.resize(N + 1);
        adj.resize(N + 1);
        tsz.resize(N + 1);
        val = {};
        sz = {};
        adj = {};
        tsz = {};
        ll ans = 0;
        for (ll i = 1; i <= N; i++) cin >> val[i];
        for (ll i = 0; i < N - 1; i++)
        {
            ll a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        dfs(1, -1);

        for (ll i = 1; i <= N; i++)
        {
            if (check(val[i]) && tsz[i].size() > 1)
            {
                ans += cal(tsz[i]);
            }
        }
        cout << ans << "\n";
    }
}
