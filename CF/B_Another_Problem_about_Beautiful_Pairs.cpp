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

    ll T;
    cin >> T;
    for (ll t = 0; t < T; t++)
    {
        ll N;
        cin >> N;
        vector<ll> nums(N);
        for (auto& n: nums) cin >> n;

        ll ans = 0;
        for (ll i = 0; i < N; i++)
        {
            for (ll k = 1; k * k <= N - 1 && k <= nums[i]; k++)
            {
                ll dist = k * nums[i];
                ll l = i - dist, r = i + dist;

                if (k == nums[i] && r < N && nums[r] == k) ans++;
                if (k < nums[i] && l >= 0 && nums[l] == k) ans++;
                if (k < nums[i] && r < N && nums[r] == k) ans++;
            }
        }

        cout << ans << "\n";
    }
}
