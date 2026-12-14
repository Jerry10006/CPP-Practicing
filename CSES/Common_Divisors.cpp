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

    int N;
    cin >> N;
    vector<int> cnt(1e6 + 5, 0);
    vector<int> nums(N);
    for (auto&n :nums) cin >> n, cnt[n]++;

    int ans = 0;
    for (int i = 1; i <= 1e6; i++)
    {
        int c = 0;
        for (int j = i; j <= 1e6; j += i)
        {
            c += cnt[j];
        }
        if (c >= 2) ans = i;
    }

    cout << ans;
    return 0;
}
