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
    vector<int> tree;
    int N;

    BIT(int n)
    {
        N = n;
        tree.resize(N + 1, 0);
    }

    void update(int pos, int val)
    {
        for (int i = pos; i <= N; i += i & -i) tree[i] += val;
        return;
    }

    int query(int pos)
    {
        int res = 0;
        if (pos <= 0) return 0;
        for (int i = pos; i > 0; i -= i & -i)
        {
            res += tree[i];
        }
        return res;
    }

    int query(int l, int r)
    {
        if (r < l) return 0;
        return query(r) - query(l - 1);
    }
};

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<pair<pii, int>> range(N);
    vector<pair<pii, pii>> left(N), right(N);
    for (int i = 0; i < N; i++)
    {
        int a, b;
        cin >> a >> b;
        range[i] = {{a, b}, i};
    }

    sort(range.begin(), range.end(), [](pair<pii, int> a, pair<pii, int> b)
    {
        auto [a1, b1] = a.first;
        auto [a2, b2] = b.first;

        if (a1 == a2) return b1 > b2;
        return a1 < a2;
    });
    vector<pair<pii, pii>> line;

    for (int i = 1; i <= N; i++)
    {
        auto [point, id] = range[i - 1];
        auto [a, b] = point;
        left[i - 1] = {{a, i}, {id, 1}};
        right[i - 1] = {{b, i}, {id, 0}};
        line.push_back(left[i - 1]), line.push_back(right[i - 1]);
    }

    sort(line.begin(), line.end(), [](pair<pii, pii> a, pair<pii, pii> b)
    {
        auto [p1, data1] = a;
        auto [p2, data2] = b;
        auto [r1, id1] = p1;
        auto [r2, id2] = p2;

        if (r1 == r2) return id1 > id2;
        return r1 < r2;
    });


    vector<int> ans1(N), ans2(N);

    BIT nalive(N), alive(N);

    for (int i = 0; i < 2 * N; i++)
    {
        auto [p, data] = line[i];
        auto [r, id] = p;
        auto [ansid, now] = data;

        if (now)
        {
            alive.update(id, 1);
        }

        if (!now)
        {
            nalive.update(id, 1);
            alive.update(id, -1);

            ans1[ansid] = nalive.query(id + 1, N);
            ans2[ansid] = alive.query(1, id - 1);
        }
    }

    for (int i = 0; i < N; i++) cout << ans1[i] << " ";
    cout << "\n";
    for  (int i = 0; i < N; i++) cout << ans2[i] << " ";
}
