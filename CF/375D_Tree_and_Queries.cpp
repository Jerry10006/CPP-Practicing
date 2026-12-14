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

struct query
{
    int l, r, k, id;
};

int N, M, B;
vector<int> col, cnt, lst, tin, tout, ans, mapping;
vector<query> q;
vector<vector<int>> adj;

int timer = -1;
void dfs(int n, int p)
{
    timer++;
    tin[n] = timer;
    mapping[timer] = col[n];

    for (auto c: adj[n])
    {
        if (c == p) continue;
        dfs(c, n);
    }
    tout[n] = timer;
    return;
}


void add(int pos)
{
    lst[++cnt[mapping[pos]]]++;
    return;
}

void remove(int pos)
{
    lst[cnt[mapping[pos]]--]--;
    return;
}


int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;
    col.resize(N + 1);
    cnt.resize(1e5 + 7);
    lst.resize(1e5 + 7, 0);
    tin.resize(N + 5);
    tout.resize(N + 5);
    ans.resize(1e5 + 7, 0);
    adj.resize(N + 1);
    mapping.resize(N + 1);
    q.resize(M);
    B = sqrt(N);
    lst[0] = N;

    for (int i = 1; i <= N; i++)
    {
        cin >> col[i];
    }
    for (int i = 0; i < N - 1; i++)
    {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, -1);

    for (int i = 0; i < M; i++)
    {
        int v, k;
        cin >> v >> k;
        q[i] = {tin[v], tout[v], k, i};
    }

    sort(q.begin(), q.end(), [](query a, query b)
    {
        int ba = a.l / B, bb = b.l / B;
        if (ba != bb) return ba < bb;

        if (ba & 1) return a.r > b.r;
        else return a.r < b.r;
    });

    int L = 0, R = -1;
    for (auto [l, r, k, id]: q)
    {
        while (L > l) add(--L);
        while (R < r) add(++R);
        while (L < l)
        {
            remove(L++);
        }
        while (R > r)
        {
            remove(R--);
        }

        ans[id] = lst[k];
    }

    for (int i = 0; i < M; i++)
    {
        cout << ans[i] << "\n";
    }

    return 0;
}
