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

const ll MOD = 1e9 + 7;
vector<ll> fac(1e6 + 5, 1), invfac(1e6 + 5, 1);
ll qpow(ll a, ll b)
{
    ll res = 1;
    a %= MOD;
    while (b > 0)
    {
        if (b & 1) res = (res * a) % MOD;
        a = (a * a) % MOD;
        b >>= 1;
    }
    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    ll N;
    cin >> N;
    for (ll i = 2; i <= 1e6; i++) fac[i] = (i * fac[i - 1]) % MOD;
    invfac[1e6] = qpow(fac[1e6], MOD - 2);
    for (ll i = 1e6; i >= 2; i--) invfac[i - 1] = (invfac[i] * i) % MOD;

    for (ll i = 0; i < N; i++)
    {
        ll a, b;
        cin >> a >> b;
        cout << fac[a] * invfac[b] % MOD * invfac[a - b] % MOD  << "\n";
    }
    return 0;
}
