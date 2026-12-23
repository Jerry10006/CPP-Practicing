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
    vector<int> times(N);
    for (auto& n: times) cin >> n;
    sort(times.begin(), times.end());
    ll total = 0, ans = 0;
    for (int i = 0; i < N; i++)
    {
        total += times[i];
        ans += total;
    }

    cout << ans;
}
