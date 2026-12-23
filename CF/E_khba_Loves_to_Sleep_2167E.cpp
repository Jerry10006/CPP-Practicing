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
int N, K, X;
vector<int> PlacePos, pos;

bool check(int val)
{
    vector<int> tmpPos = {};
    int npos = 0, i = 0, cnt = 0;
    while (npos <= X && i < N)
    {
        if (npos < pos[i] + val && npos > pos[i] - val)
        {
            npos = pos[i] + val;
            continue;
        }
        if (npos > pos[i + 1] - val)
        {
            i++;
            continue;
        }

        cnt++;
        tmpPos.push_back(npos);
        if (cnt >= K)
        {
            PlacePos = tmpPos;
            return true;
        }

        npos++;
    }
    return false;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int t = 0; t < T; t++)
    {
        cin >> N >> K >> X;
        pos = {};
        pos.resize(N + 1);
        for (int i = 0; i < N; i++) cin >> pos[i];
        pos[N] = 2 * X + 5;
        sort(pos.begin(), pos.end());
        
        int low = 0, high = X, ans = 0;

        while (low <= high)
        {
            int mid = low + (high - low) / 2;
            if (check(mid))
            {
                ans = mid;
                low = mid + 1;
            }
            else high = mid - 1;
        }

        for (auto p: PlacePos) cout << p << " ";
        cout << "\n";
    }
}
