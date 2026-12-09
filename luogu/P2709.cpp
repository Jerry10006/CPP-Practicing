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

ll N, M, K, B, now = 0;
vector<ll> nums, ans, cnt;
vector<query> q;

void add(ll pos)
{
    ll k = cnt[nums[pos]]++;
    now += 2 * k + 1;
    return;
}

void remove(ll pos)
{
    ll k = cnt[nums[pos]]--;
    now -= 2 * k - 1;
    return;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M >> K;
    B = sqrt(N);
    nums.resize(N);
    ans.resize(M);
    for (auto& n: nums) cin >> n;
    q.resize(M);
    cnt.resize(K + 1, 0);
    for (ll i = 0; i < M; i++)
    {
        ll l, r;
        cin >> l >> r;
        l--, r--;
        q[i] = {l, r, i};
    }

    sort(q.begin(), q.end(), [](query& a, query& b)
    {
        if (a.l / B != b.l / B)
        {
            return a.l / B < b.l / B;
        }
        return a.r < b.r;
    });

    ll L = -1, R = -1;

    for (auto [l, r, id]: q)
    {
        while (L >= l)
        {
            add(L);
            L--;
        }
        while (R < r)
        {
            R++;
            add(R);
        }
        while (L < l - 1)
        {
            L++;
            remove(L);
        }
        while (R > r)
        {
            remove(R);
            R--;
        }

        ans[id] = now;
    }

    for (auto a: ans) cout << a << "\n";
    return 0;
}
