#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <map>
#include <unordered_map>
#include <chrono>
#include <cmath>
#include <numeric>
using namespace std;
using ll = long long;

#define pii pair<ll, ll>

struct query
{
    ll l, r, id;
};

ll N, M, B, now = 0, total = 0, lth = 0;
vector<ll> col, cnt;
vector<string> ans;
vector<query> q;

void add(ll pos)
{
    total += lth++;
    now += cnt[col[pos]]++;
    return;
}

void remove(ll pos)
{
    total -= (lth-- - 1);
    now -= (cnt[col[pos]]-- - 1);
    return;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;
    B = sqrt(N);
    col.resize(N);
    cnt.resize(N + 1, 0);
    ans.resize(M);
    q.resize(M);

    for (auto& c: col) cin >> c;
    for (ll i = 0; i < M; i++)
    {
        ll l, r;
        cin >> l >> r;
        l--, r--;
        q[i] = {l, r, i};
    }

    sort(q.begin(), q.end(), [](query& a, query& b)
    {
        ll ba = a.l / B, bb = b.l / B;
        if (ba != bb) return ba < bb;
        if (ba & 1) return a.r > b.r;
        return a.r < b.r;
    });

    ll L = 0, R = -1;
    for (auto [l, r, id]: q)
    {
        if (l == r)
        {
            ans[id] = "0/1\n";
            continue;
        }
        while (L > l) add(--L);
        while (R < r) add(++R);
        while (L < l) remove(L++);
        while (R > r) remove(R--);

        if (now == 0)
        {
            ans[id] = "0/1\n";
            continue;
        }
        ll divide = gcd(now, total);
        ans[id] = to_string(now / divide) + "/" + to_string(total / divide) + "\n";
    }

    for (auto a: ans) cout << a;
    return 0;
}
