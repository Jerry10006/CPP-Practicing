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
struct LazyNode
{
    ll add = 0, New = -1;
};

struct segTree
{
    vector<ll> tree;
    vector<LazyNode> lazy;
    ll N;

    segTree(ll n)
    {
        N = n;
        tree.resize(4 * N + 7, 0);
        lazy.resize(4 * N + 7);
    }

    void push(int node, int l, int r)
    {
        auto& [a, n] = lazy[node];
        if (n != -1) tree[node] = n * (r - l + 1);
        tree[node] += a * (r - l + 1);

        if (l != r)
        {
            if (n != -1)
            {
                lazy[2 * node] = {a, n};
                lazy[2 * node + 1] = {a, n};
            }
            else
            {
                lazy[2 * node].add += a;
                lazy[2 * node + 1].add += a;
            }
        }

        lazy[node] = {0, -1};
    }

    void build(int node, int l, int r, vector<ll>& a)
    {
        if (l == r)
        {
            tree[node] = a[l];
            return;
        }

        int mid = l + (r - l) / 2;
        build(2 * node, l, mid, a);
        build(2 * node + 1, mid + 1, r, a);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
        return;
    }

    void update(int node, int l, int r, int ql, int qr, ll val, bool type) //type 0: increase, 1: set
    {
        push(node, l, r);
        if (r < ql || l > qr) return;
        if (ql <= l && r <= qr)
        {
            if (type) lazy[node] = {0, val};
            else lazy[node].add += val;
            push(node, l, r);
            return;
        }

        int mid = l + (r - l) / 2;
        update(2 * node, l, mid, ql, qr, val, type);
        update(2 * node + 1, mid + 1, r, ql, qr, val, type);
        tree[node] = tree[node * 2] + tree[node * 2 + 1];
        return;
    }

    ll query(int node, int l, int r, int ql, int qr)
    {
        push(node, l, r);
        if (r < ql || l > qr) return 0;
        if (ql <= l && r <= qr) return tree[node];

        int mid = l + (r - l) / 2;
        return query(2 * node, l, mid, ql, qr) + query(2 * node + 1, mid + 1, r, ql, qr);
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
            ll a, b, x;
            cin >> a >> b >> x;
            seg.update(1, 1, N, a, b, x, false);
            continue;
        }
        if (n == 2)
        {
            ll a, b, x;
            cin >> a >> b >> x;
            seg.update(1, 1, N, a, b, x, true);
            continue;
        }
        if (n == 3)
        {
            ll a, b;
            cin >> a >> b;
            cout << seg.query(1, 1, N, a, b) << "\n";
        }
    }

    return 0;
}
