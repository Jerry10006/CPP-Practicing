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

vector<int> nums;

struct segTree
{
    vector<int> tree;
    int N;

    segTree(int n)
    {
        N = n;
        tree.resize(4 * N + 5, 0);
    }

    bool find(int node, int l, int r, int num)
    {
        if (num < l || num > r) return false;
        if (l == r)
        {
            return tree[node];
        }

        int mid = l + (r - l) / 2;
        bool res = false;
        if (num <= mid)
        {
            res = res || find(node * 2, l, mid, num);
        }
        else
        {
            res = res || find(node * 2 + 1, mid + 1, r, num);
        }

        return res;
    }

    void update(int node, int l, int r, int pos, int val)
    {
        if (l == r && l == pos)
        {
            tree[node] += val;
            return;
        }

        int mid = l + (r - l) / 2;
        if (pos <= mid)
        {
            update(node * 2, l, mid, pos, val);
        }
        else
        {
            update(node * 2 + 1, mid + 1, r, pos, val);
        }

        tree[node] = tree[2 * node] + tree[2 * node + 1];
        return;
    }

    int K(int node, int l, int r, int k)
    {
        if (l == r) return l;

        int mid = l + (r - l) / 2;

        int left = tree[2 * node], right = tree[2 * node + 1];

        if (k <= left)
        {
            return K(2 * node, l, mid, k);
        }
        else
        {
            return K(2 * node + 1, mid + 1, r, k - left);
        }
    }

    int less(int node, int l, int r, int x)
    {
        if (l == r) return l < x? tree[node]: 0;

        int left = tree[2 * node], right = tree[2 * node + 1];
        int mid = l + (r - l) / 2;

        ll cnt = 0;
        if (mid < x)
        {
            cnt += left;
            cnt += less(2 * node + 1, mid + 1, r, x);
        }
        else
        {
            cnt += less(2 * node, l, mid, x);
        }

        return cnt;
    }
};

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;
    vector<pair<char, int>> query(Q);

    for (int i = 0; i < Q; i++)
    {
        char c;
        int n;
        cin >> c >> n;
        nums.push_back(n);
        query[i] = {c, n};
    }

    sort(nums.begin(), nums.end());
    nums.erase(unique(nums.begin(), nums.end()), nums.end());
    int cnt = nums.size();
    segTree segtree(cnt);

    for (auto [c, n]: query)
    {
        int pos = lower_bound(nums.begin(), nums.end(), n) - nums.begin();
        if (c == 'I' && !segtree.find(1, 0, cnt - 1, pos)) segtree.update(1, 0, cnt - 1, pos, 1);
        if (c == 'D' && segtree.find(1, 0, cnt - 1, pos)) segtree.update(1, 0, cnt - 1, pos, -1);
        if (c == 'K')
        {
            if (segtree.tree[1] < n) cout << "invalid" << "\n";
            else cout << nums[segtree.K(1, 0, cnt - 1, n)] << "\n";
        }
        if (c == 'C') cout << segtree.less(1, 0, cnt - 1, pos) << "\n";
    }

    return 0;
}
