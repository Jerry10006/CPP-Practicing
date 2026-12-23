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

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int t = 0; t < T; t++)
    {
        int N;
        cin >> N;
        vector<int> val(N), cost(N);
        ll total = 0;
        for (auto& v: val) cin >> v;
        for (auto& c: cost) cin >> c, total += c;

        vector<ll> dp(N, 0);
        for (int i = 0; i < N; i++) dp[i] = cost[i];

        for (int i = 1; i < N; i++)
        {
            for (int j = 0; j < i; j++)
            {
                if (val[j] <= val[i]) dp[i] = max(dp[i], dp[j] + cost[i]);
            }
        }

        ll ans = 0;
        for (int i = 0; i < N; i++) ans = max(ans, dp[i]);
        cout << total - ans << "\n";
    }
    return 0;
}