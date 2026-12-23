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

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    cin >> S;
    int N = S.size();
    unordered_map<char, int> no;

    int CNT = 0;
    for (int i = 0; i < N; i++)
    {
        if (no[S[i]] != 0) continue;
        no[S[i]] = CNT;
        CNT++;
    }

    vector<vector<ll>> cost(CNT, vector<ll>(CNT, 0));
    vector<ll> cnt(CNT, 0);

    for (int i = 0; i < N; i++)
    {
        int noi = no[S[i]];
        for (int j = 0; j < CNT; j++)
        {
            if (noi == j) continue;
            cost[noi][j] += cnt[j];
        }
        cnt[noi]++;
    }

    vector<int> p(CNT);
    iota(p.begin(), p.end(), 0);

    ll ans = 1e18;

    do
    {

        ll res = 0;

        for (int i = 0; i < CNT; i++)
        {
            for (int j = i + 1; j < CNT; j++)
            {
                res += cost[p[i]][p[j]];
            }
        }

        ans = min(ans, res);

    } while (next_permutation(p.begin(), p.end()));

    cout << ans;
}
