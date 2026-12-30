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

struct Node
{
    ll pre = 0, all = 0;
};

struct segTree
{
    vector<Node> tree;
    ll N;

    segTree(ll n)
    {
        N = n;
        tree.resize(4 * N + 7);
    }

    void build(int node, int l, int r, vector<ll>& a)
    {
        auto& [pre, all] = tree[node];
        if (l == r)
        {
            pre = a[l];
            all = a[l];
            return;
        }

        int mid = l + (r - l) / 2;
        build(2 * node, l, mid, a);
        build(2 * node + 1, mid + 1, r, a);
        all = tree[2 * node].all + tree[2 * node + 1].all;
        pre = max(tree[2 * node].pre, tree[2 * node].all + tree[2 * node + 1].pre);
        return;
    }

    void update(int node, int l, int r, int pos, ll val)
    {
        auto& [pre, all] = tree[node];
        if (l == r)
        {
            pre = all = val;
            return;
        }

        int mid = l + (r - l) / 2;
        if (pos <= mid) update(2 * node, l, mid, pos, val);
        else update(2 * node + 1, mid + 1, r, pos, val);

        all = tree[2 * node].all + tree[2 * node + 1].all;
        pre = max(tree[2 * node].pre, tree[2 * node].all + tree[2 * node + 1].pre);
    }

    Node query(int node, int l, int r, int ql, int qr)
    {
        if (r < ql || l > qr) return {0, 0};
        if (ql <= l && r <= qr) return tree[node];

        int mid = l + (r - l) / 2;
        auto [lp, la] = query(2 * node, l, mid, ql, qr);
        auto [rp, ra] = query(2 * node + 1, mid + 1, r, ql, qr);
        return {max(lp, la + rp), la + ra};
    }

    ll q(int node, int l, int r, int ql, int qr)
    {
        return query(node, l, r, ql, qr).pre;
    }
};

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;
    vector<ll> nums(N + 1);
    for (int i = 1; i <= N; i++) cin >> nums[i];

    segTree seg(N + 1);
    seg.build(1, 1, N, nums);

    for (int i = 0; i < Q; i++)
    {
        int n;
        cin >> n;
        if (n == 1)
        {
            ll k, u;
            cin >> k >> u;
            seg.update(1, 1, N, k, u);
        }
        if (n == 2)
        {
            ll a, b;
            cin >> a >> b;
            cout << max(0LL, seg.q(1, 1, N, a, b)) << "\n";
        }
    }
    return 0;
}
