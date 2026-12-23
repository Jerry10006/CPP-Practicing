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
const int MOD = 998244353;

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
        vector<vector<int>> adj(N + 1);
        vector<ll> total(N + 1, 0), dp(N + 1, 0);

        if (N == 1)
        {
            cout << 1 << "\n";
            continue;
        }

        for (int i = 2; i <= N; i++)
        {
            int p;
            cin >> p;
            adj[p].push_back(i);
        }

        queue<pii> q;
        dp[1] = 1;
        for (auto c: adj[1])
        {
            q.push({c, 1});
        }

        ll ans = 0;
        int cnt = 0;
        while (!q.empty())
        {
            cnt++;
            int n = q.size();
            for (int i = 0; i < n; i++)
            {
                auto [n, p] = q.front();
                q.pop();
                if (p == 1)
                {
                    dp[n] = 1;
                    total[cnt]++;
                }
                else
                {
                    dp[n] = (total[cnt - 1] - dp[p] + MOD) % MOD;
                    total[cnt] = (total[cnt] + dp[n]) % MOD;
                }

                for (auto c: adj[n])
                {
                    if (c == p) continue;
                    q.push({c, n});
                }
                ans = (ans + dp[n]) % MOD;
            }
        }
        cout << (ans + 1) % MOD << "\n";
    }
}
