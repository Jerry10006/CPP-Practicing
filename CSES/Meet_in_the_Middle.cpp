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

int N, X;
vector<ll> nums;

unordered_map<ll, ll> cnt1, cnt2;

void dfs1(int now, int stop, ll sum)
{
    if (now > stop || sum > X) return;
    cnt1[sum + nums[now]]++;
    dfs1(now + 1, stop, sum);
    dfs1(now + 1, stop, sum + nums[now]);
}

void dfs2(int now, int stop, ll sum)
{
    if (now > stop || sum > X) return;
    cnt2[sum + nums[now]]++;
    dfs2(now + 1, stop, sum);
    dfs2(now + 1, stop, sum + nums[now]);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> X;
    nums.resize(N);
    for (auto& n: nums) cin >> n;

    int mid = 1 + (N - 1) / 2;
    dfs1(0, mid - 1, 0);
    dfs2(mid, N - 1, 0);
    cnt1[0]++, cnt2[0]++;

    ll ans = 0;
    for (auto [num, cnt]: cnt1)
    {
        auto it = cnt2.find(X - num);
        if (it != cnt2.end()) ans += cnt * it -> second;
    }

    cout << ans;
}
