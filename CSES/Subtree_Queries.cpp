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

struct BIT
{
    int N;
    vector<ll> tree;

    BIT(int n, vector<int>& a)
    {
        N = n;
        tree.resize(N + 1);

        for (int i = 1; i <= N; i++)
        {
            tree[i] += a[i];
            int j = i + (i & -i);
            if (j <= N) tree[j] += tree[i];
        }
    }

    void update(int pos, int val)
    {
        for (int i = pos; i <= N; i += (i & -i))
        {
            tree[i] += val;
        }
    }

    ll query(int pos)
    {
        ll res = 0;
        for (int i = pos; i > 0; i -= (i & -i)) res += tree[i];
        return res;
    }

    ll query(int l, int r)
    {
        return query(r) - query(l - 1);
    }

};
int N, Q;
vector<int> Originval, mapping, val, sz;
vector<vector<int>> adj;

int cnt = 0;
void dfs(int n, int p)
{
    cnt++;
    mapping[n] = cnt;
    val[cnt] = Originval[n];
    sz[n] = 1;

    for (auto c: adj[n])
    {
        if (c == p) continue;
        dfs(c, n);
        sz[n] += sz[c];
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> Q;
    Originval.resize(N + 1);
    val.resize(N + 1);
    adj.resize(N + 1);
    mapping.resize(N + 1);
    sz.resize(N + 1);
    for (int i = 1; i <= N; i++) cin >> Originval[i];

    for (int i = 0; i < N - 1; i++)
    {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, -1);
    BIT bit(N, val);

    for (int i = 0; i < Q; i++)
    {
        int num;
        cin >> num;
        if (num == 1)
        {
            int s, x;
            cin >> s >> x;
            bit.update(mapping[s], -Originval[s]);
            Originval[s] = x;
            bit.update(mapping[s], x);
        }
        if (num == 2)
        {
            int s;
            cin >> s;
            cout << bit.query(mapping[s], mapping[s] + sz[s] - 1) << "\n";
        }
    }
    return 0;
}
