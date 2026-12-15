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

struct segTree
{
    vector<ll> tree, lazy;
    ll N;

    segTree(int n)
    {
        N = n;
        tree.resize(4 * N + 5);
        lazy.resize(4 * N + 5);
    }

    void build(int node, int l, int r, vector<ll>& a)
    {
        if (l == r)
        {
            tree[node] = a[l];
            return;
        }

        ll mid = l + (r - l) / 2;
        build(2 * node, l, mid, a);
        build(2 * node + 1, mid + 1, r, a);
        tree[node] = max(tree[node * 2], tree[node * 2 + 1]);
    }

    void push(int node, int l, int r)
    {
        tree[node] += lazy[node];
        if (l != r)
        {
            lazy[node * 2] += lazy[node];
            lazy[node * 2 + 1] += lazy[node];
        }
        lazy[node] = 0;
        return;
    }

    void update(int node, int l, int r, int ql, int qr, ll val)
    {
        push(node, l, r);
        if (r < ql || l > qr) return;
        if (ql <= l && r <= qr)
        {
            lazy[node] += val;
            push(node, l, r);
            return;
        }

        ll mid = l + (r - l) / 2;
        update(2 * node, l, mid, ql, qr, val);
        update(2 * node + 1, mid + 1, r, ql, qr, val);
        tree[node] = max(tree[2 * node], tree[2 * node + 1]);
    }

    ll query(int node, int l, int r, int ql, int qr)
    {
        push(node, l, r);
        if (r < ql || l > qr) return -1e18;
        if (ql <= l && r <= qr) return tree[node];

        ll mid = l + (r - l) / 2;
        return max(query(node * 2, l, mid, ql, qr), query(2 * node + 1, mid + 1, r, ql, qr));
    }
};

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    segTree seg_tree(N + 1);
    vector<vector<pii>> events(N + 2);
    vector<ll> temp(N + 1, 0);
    seg_tree.build(1, 0, N, temp);


    for (int i = 0; i < M; i++)
    {
        ll l, r, a;
        cin >> l >> r >> a;
        events[l].push_back({l - 1, a});
        events[r + 1].push_back({l - 1, -a});
    }

    ll ans = 0;
    for (int i = 1; i <= N + 1; i++)
    {
        for (auto [r, val]: events[i])
        {
            seg_tree.update(1, 0, N, 0, r, val);
        }

        ll tans = seg_tree.query(1, 0, N, 0, i - 1);
        ans = max(ans, tans);
        seg_tree.update(1, 0, N, i, i, tans);
    }

    cout << ans;
    return 0;
}
