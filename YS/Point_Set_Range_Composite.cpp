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

const ll MOD = 998244353;

struct segTree
{
    vector<pii> tree;
    int N;

    segTree(int n)
    {
        N = n;
        tree.resize(4 * N + 5);
    }

    void init(int node, int l, int r, vector<pii>& a)
    {
        if (l == r)
        {
            tree[node] = a[l];
            return;
        }

        int mid = l + (r - l) / 2;
        init(2 * node, l, mid, a);
        init(2 * node + 1, mid + 1, r, a);
        auto [al, bl] = tree[2 * node];
        auto [ar, br] = tree[2 * node + 1];
        auto& [nl, nr] = tree[node];
        nl = al * ar % MOD;
        nr = (ar * bl % MOD + br % MOD) % MOD;
    }

    void update(int node, int l, int r, int pos, pii a)
    {
        if (l == r)
        {
            tree[node] = a;
            return;
        }

        int mid = l + (r - l) / 2;
        if (pos <= mid) update(2 * node, l, mid, pos, a);
        else update(2 * node + 1, mid + 1, r, pos, a);

        auto [al, bl] = tree[2 * node];
        auto [ar, br] = tree[2 * node + 1];
        auto& [nl, nr] = tree[node];
        nl = al * ar % MOD;
        nr = (ar * bl % MOD + br % MOD) % MOD;
    }

    pii query(int node, int l, int r, int ql, int qr)
    {
        if (qr < l || r < ql) return {1, 0};
        if (ql <= l && r <= qr) return tree[node];

        int mid = l + (r - l) / 2;
        pii left = query(2 * node, l, mid, ql, qr), right = query(2 * node + 1, mid + 1, r, ql, qr);
        auto [al, bl] = left;
        auto [ar, br] = right;
        ll nl = al * ar % MOD, nr = (ar * bl % MOD + br % MOD) % MOD;
        return {nl, nr};
    }
};

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;
    vector<pii> nums(N);
    for (auto& [a, b]: nums) cin >> a >> b;

    segTree segtree(N);
    segtree.init(1, 0, N - 1, nums);

    for (int i = 0; i < Q; i++)
    {
        int n;
        cin >> n;
        if (n == 0)
        {
            ll p, c, d;
            cin >> p >> c >> d;
            segtree.update(1, 0, N - 1, p, {c, d});
        }
        if (n == 1)
        {
            ll l, r, x;
            cin >> l >> r >> x;
            pii a = segtree.query(1, 0, N - 1, l, r - 1);
            auto [al, ar] = a;
            cout << (al * x % MOD + ar % MOD) % MOD << "\n";
        }
    }
}