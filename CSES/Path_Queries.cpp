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

struct BIT
{
    vector<ll> tree;
    ll N;

    BIT(ll n)
    {
        N = n;
        tree.resize(N + 2, 0);
    }

    void update(ll pos, ll add)
    {
        for (ll i = pos; i <= N + 1; i += i & -i) tree[i] += add;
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

ll N, Q;
vector<ll> val, sum;
vector<ll> tin, tout;
vector<vector<ll>> adj;

ll timer = 0;
void dfs(ll n, ll p)
{
    timer++;
    tin[n] = timer;
    sum[n] = val[n];
    if (p != -1) sum[n] += sum[p];

    for (auto c: adj[n])
    {
        if (c == p) continue;
        dfs(c, n);
    }

    tout[n] = timer;
    return;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> Q;
    val.resize(N + 1);
    tin.resize(N + 1);
    tout.resize(N + 1);
    adj.resize(N + 1);
    sum.resize(N + 1);

    for (ll i = 1; i <= N; i++) cin >> val[i];
    for (ll i = 0; i < N - 1; i++)
    {
        ll a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, -1);
    BIT delta(N);

    for (ll i = 0; i < Q; i++)
    {
        ll n;
        cin >> n;
        if (n == 1)
        {
            ll s, x;
            cin >> s >> x;
            ll dif = x - val[s];

            delta.update(tin[s], dif);
            delta.update(tout[s] + 1, -dif);

            val[s] = x;
        }
        if (n == 2)
        {
            ll s;
            cin >> s;
            cout << sum[s] + delta.query(1, tin[s]) << "\n";
        }
    }

    return 0;
}
