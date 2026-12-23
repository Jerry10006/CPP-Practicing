#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <map>
#include <unordered_map>
#include <chrono>
#include <cmath>
#include <set>
using namespace std;
using ll = long long;

#define pii pair<ll, ll>

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int t = 0; t < T; t++)
    {
        int N, Ax, Ay, Bx, By;
        cin >> N >> Ax >> Ay >> Bx >> By;

        vector<ll> x(N), y(N);
        vector<pii> pos(N);

        for (int i = 0; i < N; i++)
        {
            int a;
            cin >> a;
            x[i] = a;
            pos[i].first = a;
        }

        for (int i = 0; i < N; i++)
        {
            int a;
            cin >> a;
            y[i] = a;
            pos[i].second = a;
        }

        x.push_back(Ax), x.push_back(Bx);
        y.push_back(Ay), y.push_back(By);
        pos.push_back({Ax, Ay});
        pos.push_back({Bx, By});

        sort(x.begin(), x.end());
        sort(y.begin(), y.end());

        x.erase(unique(x.begin(), x.end()), x.end());
        y.erase(unique(y.begin(), y.end()), y.end());
        vector<set<ll>> mapping(x.size());
        for (auto [xx, yy]: pos)
        {
            int xpos = lower_bound(x.begin(), x.end(), xx) - x.begin();

            mapping[xpos].insert(yy);
        }

        vector<vector<ll>> dp(x.size(), vector<ll>(2, 1e18)); //dp[i][0]往下, dp[i][1]往上

        dp[0][0] = abs(*mapping[0].rbegin() - *mapping[0].begin());
        dp[0][1] = abs(*mapping[0].begin() - *mapping[0].rbegin());


        for (int i = 1; i < x.size(); i++)
        {
            dp[i][0] = (x[i] - x[i - 1]) + min(
                dp[i - 1][1] + abs(*mapping[i - 1].begin() - *mapping[i].begin()) + abs(*mapping[i].rbegin() - *mapping[i].begin()),
                dp[i - 1][0] + abs(*mapping[i - 1].rbegin() - *mapping[i].begin()) + abs(*mapping[i].begin() - *mapping[i].rbegin())
            );

            dp[i][1] = (x[i] - x[i - 1]) + min(
                dp[i - 1][0] + abs(*mapping[i - 1].rbegin() - *mapping[i].rbegin()) + abs(*mapping[i].rbegin() - *mapping[i].begin()),
                dp[i - 1][1] + abs(*mapping[i - 1].begin() - *mapping[i].rbegin()) + abs(*mapping[i].rbegin() - *mapping[i].begin())
            );
        }

        cout << min(dp[x.size() - 1][0], dp[x.size() - 1][1]) << "\n";
    }
}
