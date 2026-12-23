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
        vector<int> nums(N);
        for (auto& n: nums) cin >> n;
        if (N == 1)
        {
            cout << nums[0] << "\n";
            continue;
        }

        ll ans = 0, sum = 0, range = 0;
        for (int i = 0; i < N - 1; i++)
        {
            sum += nums[i];
            range++;

            if (i == N - 2)
            {
                if (sum > 0)
                {
                    ans += sum;
                    ans += nums[i + 1];
                    continue;
                }
                if (sum + nums[i + 1] <= sum)
                {
                    ans += abs(sum + nums[i + 1]);
                    continue;
                }
            }


            if (sum > 0)
            {
                if (abs(sum + nums[i + 1]) > sum) continue;
                ans += sum;
                sum = 0;
                range = 0;
            }
            else
            {
                if (range <= 1) continue;
                if (sum + nums[i + 1] <= sum) continue;
                ans += abs(sum);
                range = 0;
                sum = 0;
            }
        }
        cout << ans << "\n";
    }
}
