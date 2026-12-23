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
struct point
{
    ll l, r, max, total;
};

struct segTree
{
    vector<point> tree;
    int N;

    segTree(int n)
    {
        N = n;
        tree.resize(4 * N + 5);
    }

    void build(int node, int l, int r, vector<ll>& a)
    {
        point& p = tree[node];
        if (l == r)
        {
            p.l = p.r = p.max = p.total = a[l];
            return;
        }

        int mid = l + (r - l) / 2;
        build(2 * node, l, mid, a);
        build(2 * node + 1, mid + 1, r, a);

        point left = tree[2 * node], right = tree[2 * node + 1];

        p.l = max(left.l, left.total + right.l);
        p.r = max(right.r, right.total + left.r);
        p.total = left.total + right.total;
        p.max = max({left.max, right.max, left.r + right.l});
    }

    void update(int node, int l, int r, int pos, ll val)
    {
        point& p = tree[node];
        if (l == r)
        {
            p.l = p.r = p.max = p.total = val;
            return;
        }

        int mid = l + (r - l) / 2;
        if (pos <= mid)
        {
            update(2 * node, l, mid, pos, val);
        }
        else update(2 * node + 1, mid + 1, r, pos, val);

        point left = tree[2 * node], right = tree[2 * node + 1];

        p.l = max(left.l, left.total + right.l);
        p.r = max(right.r, right.total + left.r);
        p.total = left.total + right.total;
        p.max = max({left.max, right.max, left.r + right.l});
    }
};

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<ll> nums(N + 1);
    for (int i = 1; i <= N; i++) cin >> nums[i];

    segTree segtree(N + 1);
    segtree.build(1, 1, N, nums);

    for (int i = 0; i < M; i++)
    {
        ll k, x;
        cin >> k >> x;
        segtree.update(1, 1, N, k, x);
        cout << max(0LL, segtree.tree[1].max) << "\n";
    }
    return 0;
}
