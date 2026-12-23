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

#define pii pair<int, int>

const ll MAX = 1e6, MOD = 998244353;
vector<ll> fac(MAX + 7), invfac(MAX + 7);

ll qpow(ll a, ll b)
{
    ll res = 1;
    a %= MOD;
    while (b > 0)
    {
        if (b & 1)
        {
            res = res * a % MOD;
        }
        a = a * a % MOD;
        b >>= 1;
    }

    return res;
}

void init()
{
    fac[0] = 1;
    for (int i = 1; i <= MAX; i++) fac[i] = fac[i - 1] * i % MOD;
    invfac[MAX] = qpow(fac[MAX], MOD - 2);
    for (int i = MAX - 1; i >= 0; i--)
    {
        invfac[i] = invfac[i + 1] * (i + 1) % MOD;
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    init();
    for (int t = 0; t < T; t++)
    {
        int N;
        cin >> N;
        vector<ll> nums(N + 1);
        for (auto& n: nums) cin >> n;
        ll total = accumulate(nums.begin(), nums.end(), 0LL);
        ll j = total / N, r = total % N;

        ll cnt = 0;
        bool ok = true;
        for (int i = 1; i <= N; i++)
        {
            if (nums[i] > j + 1)
            {
                ok = false;
                break;
            }
            if (nums[i] == j + 1) cnt++;
        }

        if (cnt > r) ok = false;
        if (!ok)
        {
            cout << 0 << "\n";
            continue;
        }

        ll ans = fac[N - cnt] * invfac[r - cnt] % MOD;
        ans = ans * fac[r] % MOD;
        cout << ans << "\n";
    }
    return 0;
}
