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

ll N, Q;
const ll LOG = 30;
vector<vector<pair<pii, ll>>> adj;
vector<ll> no;
vector<ll> tin, tout, mapping;
vector<ll> weight;
vector<ll> levels;
vector<vector<ll>> up;

struct BIT
{
    vector<ll> tree;
    ll N;

    BIT (ll n)
    {
        N = n;
        tree.resize(N + 1);
    }

    void update(ll pos, ll val)
    {
        for (ll i = pos; i <= N; i += i & -i) tree[i] += val;
    }

    ll query(ll pos)
    {
        ll res = 0;
        for (ll i = pos; i > 0; i -= i & -i) res += tree[i];
        return res;
    }

    ll query(ll l, ll r)
    {
        return query(r) - query(l - 1);
    }
};

ll timer = 0;
void dfs(ll n, ll p, ll l)
{
    timer++;
    tin[n] = timer;
    mapping[timer] = n;
    levels[n] = l;

    if (n != 1)
    {
        up[n][0] = p;
        for (ll j = 1; j < LOG; j++) up[n][j] = up[up[n][j - 1]][j - 1];
    }

    for (auto [data ,id]: adj[n])
    {
        auto [c, w] = data;
        if (c == p) continue;
        no[id] = c;
        weight[c] = weight[n] + w;
        dfs(c, n, l + 1);
    }

    tout[n] = timer;
    return;
}

ll LCA(ll a, ll b)
{
    if (levels[a] < levels[b]) swap(a, b);
    ll diff = levels[a] - levels[b];

    for (ll i = 0; i < LOG; i++)
    {
        if (diff & (1 << i)) a = up[a][i];
    }

    if (a == b) return a;

    for (ll j = LOG - 1; j >= 0; j--)
    {
        if (up[a][j] != up[b][j]) a = up[a][j], b = up[b][j];
    }

    return up[a][0];
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N;
    adj.resize(N + 1);
    no.resize(N);
    tin.resize(N + 1);
    tout.resize(N + 1);
    mapping.resize(N + 1);
    weight.resize(N + 1);
    levels.resize(N + 1);
    up.resize(N + 1, vector<ll>(LOG));
    vector<pair<pii, ll>> edge(N + 1);
    weight[1] = 0;

    for (ll i = 1; i <= N - 1; i++)
    {
        ll u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({{v, w}, i});
        adj[v].push_back({{u, w}, i});
        edge[i] = {{u, v}, w};
    }

    for (ll j = 0; j < LOG; j++) up[1][j] = 1;

    dfs(1, -1, 1);
    BIT bit(N);

    cin >> Q;

    for (ll q = 0; q < Q; q++)
    {
        ll n;
        cin >> n;

        if (n == 1)
        {
            ll i, w;
            cin >> i >> w;

            ll node = no[i];
            auto& [num, weigh] = edge[i];

            ll diff = w - weigh;
            weigh = w;
            bit.update(tin[node], diff);
            bit.update(tout[node] + 1, -diff);
        }
        if (n == 2)
        {
            ll u, v;
            cin >> u >> v;
            ll lca = LCA(u, v);
            cout << (weight[u] + bit.query(tin[u])) + (weight[v] + bit.query(tin[v])) - 2 * (weight[lca] + bit.query(tin[lca])) << "\n";
        }
    }
}
