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

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    ll N;
    cin >> N;
    vector<ll> p(N), c(N);
    for (auto& P: p) cin >> P;
    for (auto& C: c) cin >> C;
    
    sort(p.begin(), p.end());
    sort(c.begin(), c.end());
    
    ll ans = 0;
    for (ll i = 0; i < N; i++)
    {
        ans += abs(p[i] - c[i]);
    }
    
    cout << ans;
    return 0;
}
