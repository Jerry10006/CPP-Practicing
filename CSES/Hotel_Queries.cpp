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

struct segTree
{
    vector<ll> tree;
    int N;

    segTree(int n)
    {
        N = n;
        tree.resize(4 * N + 5);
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

        tree[node] = max(tree[2 * node], tree[2 * node + 1]);
        return;
    }

    int query(int node, int l, int r, ll val)
    {
        if (l == r && val <= tree[node])
        {
            tree[node] -= val;
            return l;
        }

        int mid = l + (r - l) / 2;
        ll left = tree[2 * node], right = tree[2 * node + 1];
        if (left < val && right < val) return 0;
        int no;
        if (left >= val)
        {
            no = query(2 * node, l, mid, val);
        }
        else if (right >= val)
        {
            no =  query(2 * node + 1, mid + 1, r, val);
        }

        tree[node] = max(tree[2 * node], tree[2 * node + 1]);
        return no;
    }
};

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<ll> rooms(N + 1);
    for (int i = 1; i <= N; i++) cin >> rooms[i];


    segTree segtree(N);
    segtree.build(1, 1, N, rooms);


    for (int i = 0; i < M; i++)
    {
        ll a;
        cin >> a;
        cout << segtree.query(1, 1, N, a) << " ";
    }
}
